#pragma once
#include <vector>
#include <cstdint>
#include <unordered_map>

enum class Biome : uint8_t { PLAINS = 0, DESERT = 1, FOREST = 2, MOUNTAIN = 3, OCEAN = 4 };

class Chunk {
public:
    static constexpr int SIZE_X = 16;
    static constexpr int SIZE_Y = 256;
    static constexpr int SIZE_Z = 16;
    Chunk();
    uint8_t get(int x, int y, int z) const;
    void set(int x, int y, int z, uint8_t v);
    void generateFlat(uint8_t groundBlock = 1, int groundHeight = 64);
    const uint8_t* data() const { return blocks.data(); }
    uint8_t* data() { return blocks.data(); }
private:
    std::vector<uint8_t> blocks; // SIZE_X * SIZE_Y * SIZE_Z
    inline int idx(int x,int y,int z) const { return x + SIZE_X * (z + SIZE_Z * y); }
};

class World {
public:
    World();
    void createDefault();
    void clearChunks();
    void ensureChunks(int centerCx, int centerCz, int radius);
    void unloadFarChunks(int centerCx, int centerCz, int radius);
    Chunk& chunkAt(int cx, int cy, int cz);
    const Chunk& chunkAt(int cx, int cy, int cz) const;
    void setChunk(int cx, int cz, Chunk &&chunk);
    const std::unordered_map<int64_t, Chunk>& getLoadedChunks() const;
    void setSeed(uint64_t seed);
    uint64_t getSeed() const;
    uint8_t blockAt(int wx, int y, int wz) const;
    // generation
    void generateChunk(int cx, int cz);
    Biome biomeAt(int cx, int cz) const;
    static void unpackKey(int64_t key, int &cx, int &cz);
private:
    // map keyed by (cx,cz) packed into int64
    std::unordered_map<int64_t, Chunk> chunks;
    int64_t packKey(int cx, int cz) const { return ( (int64_t)(uint32_t)cx << 32) | (uint32_t)cz; }
    uint64_t worldSeed = 0x9E3779B97F4A7C15ULL;
};
