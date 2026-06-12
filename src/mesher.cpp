#include "mesher.h"
#include "world.h"

static inline bool isEmpty(const uint8_t* blocks, int x,int y,int z) {
    if (x<0||y<0||z<0||x>=Chunk::SIZE_X||y>=Chunk::SIZE_Y||z>=Chunk::SIZE_Z) return true;
    int idx = x + Chunk::SIZE_X * (z + Chunk::SIZE_Z * y);
    return blocks[idx] == 0;
}

Mesh buildChunkMesh(const uint8_t* blocks) {
    Mesh m;
    for (int x=0;x<Chunk::SIZE_X;++x) for (int y=0;y<Chunk::SIZE_Y;++y) for (int z=0;z<Chunk::SIZE_Z;++z) {
        int idx = x + Chunk::SIZE_X * (z + Chunk::SIZE_Z * y);
        uint8_t b = blocks[idx];
        if (b==0) continue;
        // six faces
        const float fx = (float)x; const float fy = (float)y; const float fz = (float)z;
        auto pushQuad = [&](float ax,float ay,float az,float bx,float by,float bz,float cx,float cy,float cz,float dx,float dy,float dz, float r,float g,float bcol){
            // two triangles as quads are rendered via verts
            m.verts.insert(m.verts.end(), {ax,ay,az, bx,by,bz, cx,cy,cz, dx,dy,dz});
            for (int i=0;i<4;++i) m.cols.insert(m.cols.end(), {r,g,bcol});
        };
        // +X face
        if (isEmpty(blocks,x+1,y,z)) pushQuad(
            fx+1, fy, fz,
            fx+1, fy, fz+1,
            fx+1, fy+1, fz+1,
            fx+1, fy+1, fz,
            0.8f,0.6f,0.4f
        );
        // -X face
        if (isEmpty(blocks,x-1,y,z)) pushQuad(
            fx, fy, fz,
            fx, fy+1, fz,
            fx, fy+1, fz+1,
            fx, fy, fz+1,
            0.8f,0.6f,0.4f
        );
        // +Y face
        if (isEmpty(blocks,x,y+1,z)) pushQuad(
            fx, fy+1, fz,
            fx, fy+1, fz+1,
            fx+1, fy+1, fz+1,
            fx+1, fy+1, fz,
            0.4f,0.8f,0.3f
        );
        // -Y face
        if (isEmpty(blocks,x,y-1,z)) pushQuad(
            fx, fy, fz,
            fx+1, fy, fz,
            fx+1, fy, fz+1,
            fx, fy, fz+1,
            0.5f,0.35f,0.2f
        );
        // +Z face
        if (isEmpty(blocks,x,y,z+1)) pushQuad(
            fx, fy, fz+1,
            fx+1, fy, fz+1,
            fx+1, fy+1, fz+1,
            fx, fy+1, fz+1,
            0.7f,0.5f,0.3f
        );
        // -Z face
        if (isEmpty(blocks,x,y,z-1)) pushQuad(
            fx, fy, fz,
            fx, fy+1, fz,
            fx+1, fy+1, fz,
            fx+1, fy, fz,
            0.7f,0.5f,0.3f
        );
    }
    return m;
}
