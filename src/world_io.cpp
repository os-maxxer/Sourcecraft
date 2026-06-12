#include "world_io.h"
#include "world.h"
#include <fstream>
#include <cstdint>
#include <cstring>

static const char WORLD_MAGIC[8] = {'S','O','U','R','C','E','C','R'};
static const uint32_t WORLD_VERSION = 1;

bool saveWorld(const World &w, const std::string &path) {
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;

    out.write(WORLD_MAGIC, sizeof(WORLD_MAGIC));
    out.write(reinterpret_cast<const char*>(&WORLD_VERSION), sizeof(WORLD_VERSION));
    uint64_t seed = w.getSeed();
    out.write(reinterpret_cast<const char*>(&seed), sizeof(seed));

    const auto &chunks = w.getLoadedChunks();
    uint32_t count = (uint32_t)chunks.size();
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (const auto &entry : chunks) {
        int cx, cz;
        World::unpackKey(entry.first, cx, cz);
        out.write(reinterpret_cast<const char*>(&cx), sizeof(cx));
        out.write(reinterpret_cast<const char*>(&cz), sizeof(cz));
        out.write(reinterpret_cast<const char*>(entry.second.data()), Chunk::SIZE_X * Chunk::SIZE_Y * Chunk::SIZE_Z);
    }
    return out.good();
}

bool loadWorld(World &w, const std::string &path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;

    char magic[sizeof(WORLD_MAGIC)];
    in.read(magic, sizeof(magic));
    if (!in.good() || std::memcmp(magic, WORLD_MAGIC, sizeof(WORLD_MAGIC)) != 0) return false;

    uint32_t version = 0;
    in.read(reinterpret_cast<char*>(&version), sizeof(version));
    if (!in.good() || version != WORLD_VERSION) return false;

    uint64_t seed = 0;
    in.read(reinterpret_cast<char*>(&seed), sizeof(seed));
    if (!in.good()) return false;
    w.setSeed(seed);

    uint32_t count = 0;
    in.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (!in.good()) return false;

    w.clearChunks();
    for (uint32_t i = 0; i < count; ++i) {
        int cx = 0, cz = 0;
        in.read(reinterpret_cast<char*>(&cx), sizeof(cx));
        in.read(reinterpret_cast<char*>(&cz), sizeof(cz));
        if (!in.good()) return false;
        Chunk chunk;
        in.read(reinterpret_cast<char*>(chunk.data()), Chunk::SIZE_X * Chunk::SIZE_Y * Chunk::SIZE_Z);
        if (!in.good()) return false;
        w.setChunk(cx, cz, std::move(chunk));
    }
    return true;
}
