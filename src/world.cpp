#include "world.h"
#include <algorithm>
#include <random>
#include <chrono>
#include <cmath>
#include <fstream>

static inline uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

static inline double lerp(double a, double b, double t) {
    return a + (b - a) * t;
}

static inline double fade(double t) {
    return t * t * t * (t * (t * 6 - 15) + 10);
}

static double valueNoise(int x, int z, uint64_t seed) {
    uint64_t h = splitmix64(((uint64_t)(uint32_t)x * 0x9e3779b97f4a7c15ULL) ^ ((uint64_t)(uint32_t)z * 0xc2b2ae3d27d4eb4fULL) ^ seed);
    return ((h >> 1) & 0x7fffffffffffffffULL) / double(0x7fffffffffffffffULL) * 2.0 - 1.0;
}

static double smoothNoise(double x, double z, uint64_t seed) {
    int x0 = (int)std::floor(x);
    int z0 = (int)std::floor(z);
    double dx = x - x0;
    double dz = z - z0;
    double n00 = valueNoise(x0, z0, seed);
    double n10 = valueNoise(x0 + 1, z0, seed);
    double n01 = valueNoise(x0, z0 + 1, seed);
    double n11 = valueNoise(x0 + 1, z0 + 1, seed);
    double ix0 = lerp(n00, n10, fade(dx));
    double ix1 = lerp(n01, n11, fade(dx));
    return lerp(ix0, ix1, fade(dz));
}

static double fractalNoise(double x, double z, uint64_t seed) {
    double total = 0.0;
    double amplitude = 1.0;
    double frequency = 1.0;
    double maxValue = 0.0;
    for (int octave = 0; octave < 4; ++octave) {
        total += smoothNoise(x * frequency, z * frequency, seed + (uint64_t)octave * 0x9e3779b97f4a7c15ULL) * amplitude;
        maxValue += amplitude;
        amplitude *= 0.5;
        frequency *= 2.0;
    }
    return total / maxValue;
}

static int floorDiv(int value, int divisor) {
    int quotient = value / divisor;
    if ((value ^ divisor) < 0 && value % divisor) {
        quotient -= 1;
    }
    return quotient;
}

Chunk::Chunk() {
    blocks.resize(SIZE_X * SIZE_Y * SIZE_Z);
}

uint8_t Chunk::get(int x, int y, int z) const {
    if (x < 0 || y < 0 || z < 0 || x >= SIZE_X || y >= SIZE_Y || z >= SIZE_Z) return 0;
    return blocks[idx(x, y, z)];
}

void Chunk::set(int x, int y, int z, uint8_t v) {
    if (x < 0 || y < 0 || z < 0 || x >= SIZE_X || y >= SIZE_Y || z >= SIZE_Z) return;
    blocks[idx(x, y, z)] = v;
}

void Chunk::generateFlat(uint8_t groundBlock, int groundHeight) {
    std::fill(blocks.begin(), blocks.end(), 0);
    if (groundHeight < 0) groundHeight = 0;
    if (groundHeight > SIZE_Y - 1) groundHeight = SIZE_Y - 1;
    for (int x = 0; x < SIZE_X; ++x)
        for (int z = 0; z < SIZE_Z; ++z) {
            for (int y = 0; y < groundHeight; ++y) {
                set(x, y, z, groundBlock);
            }
        }
}

World::World() {
    worldSeed = (uint64_t)std::chrono::high_resolution_clock::now().time_since_epoch().count();
}

void World::clearChunks() {
    chunks.clear();
}

void World::ensureChunks(int centerCx, int centerCz, int radius) {
    for (int cz = centerCz - radius; cz <= centerCz + radius; ++cz) {
        for (int cx = centerCx - radius; cx <= centerCx + radius; ++cx) {
            generateChunk(cx, cz);
        }
    }
}

void World::unloadFarChunks(int centerCx, int centerCz, int radius) {
    for (auto it = chunks.begin(); it != chunks.end();) {
        int cx, cz;
        unpackKey(it->first, cx, cz);
        int dx = std::abs(cx - centerCx);
        int dz = std::abs(cz - centerCz);
        if (std::max(dx, dz) > radius) {
            it = chunks.erase(it);
        } else {
            ++it;
        }
    }
}

Chunk& World::chunkAt(int cx, int cy, int cz) {
    int64_t key = packKey(cx, cz);
    auto it = chunks.find(key);
    if (it == chunks.end()) {
        generateChunk(cx, cz);
        it = chunks.find(key);
    }
    return it->second;
}

const Chunk& World::chunkAt(int cx, int cy, int cz) const {
    int64_t key = packKey(cx, cz);
    auto it = chunks.find(key);
    if (it == chunks.end()) {
        static Chunk emptyChunk;
        return emptyChunk;
    }
    return it->second;
}

void World::setChunk(int cx, int cz, Chunk &&chunk) {
    chunks[packKey(cx, cz)] = std::move(chunk);
}

const std::unordered_map<int64_t, Chunk>& World::getLoadedChunks() const {
    return chunks;
}

void World::setSeed(uint64_t seed) {
    worldSeed = seed;
}

uint64_t World::getSeed() const {
    return worldSeed;
}

uint8_t World::blockAt(int wx, int y, int wz) const {
    if (y < 0 || y >= Chunk::SIZE_Y) return 0;
    int cx = floorDiv(wx, Chunk::SIZE_X);
    int cz = floorDiv(wz, Chunk::SIZE_Z);
    int lx = wx - cx * Chunk::SIZE_X;
    int lz = wz - cz * Chunk::SIZE_Z;
    return chunkAt(cx, 0, cz).get(lx, y, lz);
}

Biome World::biomeAt(int cx, int cz) const {
    uint64_t key = ((uint64_t)(uint32_t)cx << 32) | (uint32_t)cz;
    uint64_t v = splitmix64(key ^ worldSeed);
    double n = (v & 0xffffffffULL) / double(0xffffffffULL);
    if (n < 0.12) return Biome::OCEAN;
    if (n < 0.45) return Biome::PLAINS;
    if (n < 0.62) return Biome::FOREST;
    if (n < 0.85) return Biome::DESERT;
    return Biome::MOUNTAIN;
}

void World::generateChunk(int cx, int cz) {
    int64_t key = packKey(cx, cz);
    auto it = chunks.find(key);
    if (it != chunks.end()) return;

    Chunk c;
    uint64_t localSeed = splitmix64(packKey(cx, cz) ^ worldSeed);
    std::mt19937_64 rng(localSeed);
    std::uniform_real_distribution<double> ud(0.0, 1.0);

    Biome b = biomeAt(cx, cz);
    int waterLevel = 62;

    for (int x = 0; x < Chunk::SIZE_X; ++x) {
        for (int z = 0; z < Chunk::SIZE_Z; ++z) {
            int worldX = cx * Chunk::SIZE_X + x;
            int worldZ = cz * Chunk::SIZE_Z + z;
            double baseNoise = fractalNoise(worldX * 0.014, worldZ * 0.014, worldSeed);
            double hillNoise = fractalNoise(worldX * 0.06, worldZ * 0.06, worldSeed + 0x9e3779b97f4a7c15ULL);
            double detailNoise = fractalNoise(worldX * 0.22, worldZ * 0.22, localSeed);

            int height = 64;
            switch (b) {
                case Biome::PLAINS:
                    height = 64 + (int)floor(baseNoise * 8.0 + hillNoise * 4.0 + detailNoise * 2.0);
                    break;
                case Biome::FOREST:
                    height = 66 + (int)floor(baseNoise * 9.0 + hillNoise * 5.0 + detailNoise * 2.0);
                    break;
                case Biome::DESERT:
                    height = 62 + (int)floor(baseNoise * 6.0 + hillNoise * 3.0 + detailNoise * 2.0);
                    break;
                case Biome::MOUNTAIN:
                    height = 90 + (int)floor(baseNoise * 20.0 + hillNoise * 14.0 + detailNoise * 3.0);
                    break;
                case Biome::OCEAN:
                    height = 50 + (int)floor(baseNoise * 4.0 + detailNoise * 2.0);
                    break;
            }
            if (height < 1) height = 1;
            if (height > Chunk::SIZE_Y - 1) height = Chunk::SIZE_Y - 1;

            for (int y = 0; y <= height; ++y) {
                if (b == Biome::DESERT) {
                    c.set(x, y, z, 3);
                } else if (b == Biome::MOUNTAIN) {
                    if (y > height - 3) c.set(x, y, z, 8);
                    else c.set(x, y, z, 4);
                } else if (b == Biome::OCEAN) {
                    if (y < height - 2) c.set(x, y, z, 4);
                    else c.set(x, y, z, 2);
                } else {
                    if (y == height) c.set(x, y, z, 1);
                    else if (y > height - 5) c.set(x, y, z, 2);
                    else c.set(x, y, z, 4);
                }
            }

            if (height < waterLevel) {
                for (int y = height + 1; y <= waterLevel; ++y) {
                    c.set(x, y, z, 7);
                }
            }

            if (b == Biome::FOREST) {
                if (ud(rng) < 0.08 && height + 6 < Chunk::SIZE_Y) {
                    int trunkTop = height + 1;
                    for (int ty = height + 1; ty <= trunkTop + 4; ++ty) {
                        c.set(x, ty, z, 5);
                    }
                    for (int lx = -2; lx <= 2; ++lx) {
                        for (int lz = -2; lz <= 2; ++lz) {
                            for (int ly = 0; ly <= 2; ++ly) {
                                int ax = x + lx;
                                int az = z + lz;
                                int ay = trunkTop + ly;
                                if (ax >= 0 && az >= 0 && ax < Chunk::SIZE_X && az < Chunk::SIZE_Z && ay < Chunk::SIZE_Y) {
                                    if (c.get(ax, ay, az) == 0) {
                                        c.set(ax, ay, az, 6);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    chunks.emplace(key, std::move(c));
}

void World::unpackKey(int64_t key, int &cx, int &cz) {
    cx = (int)(key >> 32);
    cz = (int)(key & 0xffffffffULL);
}
