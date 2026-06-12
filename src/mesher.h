#pragma once
#include <vector>
#include <cstdint>

struct Mesh {
    std::vector<float> verts; // x,y,z
    std::vector<float> cols;  // r,g,b
};

// Build a naive face-culling mesh for a single chunk
Mesh buildChunkMesh(const uint8_t* blocks);
