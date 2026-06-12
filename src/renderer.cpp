#include "renderer.h"
#include "mesher.h"
#include <SDL2/SDL_opengl.h>
#include <SDL2/SDL_ttf.h>
#include <GL/gl.h>

void setupGL(int w, int h) {
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, w, h, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void drawRect(float x, float y, float w, float h, float r, float g, float b) {
    glColor3f(r,g,b);
    glBegin(GL_QUADS);
    glVertex2f(x,y);
    glVertex2f(x+w,y);
    glVertex2f(x+w,y+h);
    glVertex2f(x,y+h);
    glEnd();
}

static GLuint textureFromSurface(SDL_Surface* surf) {
    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    int w = surf->w, h = surf->h;
    SDL_Surface* s = SDL_ConvertSurfaceFormat(surf, SDL_PIXELFORMAT_ABGR8888, 0);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, s->pixels);
    SDL_FreeSurface(s);
    return tex;
}

void drawText(TTF_Font* font, const std::string &text, int x, int y) {
    if (!font) return;
    SDL_Color col = {255,255,255,255};
    SDL_Surface* surf = TTF_RenderUTF8_Blended(font, text.c_str(), col);
    if (!surf) return;
    GLuint tex = textureFromSurface(surf);
    int w = surf->w, h = surf->h;
    SDL_FreeSurface(surf);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex);
    glColor3f(1,1,1);
    glBegin(GL_QUADS);
    glTexCoord2f(0,0); glVertex2f(x, y);
    glTexCoord2f(1,0); glVertex2f(x+w, y);
    glTexCoord2f(1,1); glVertex2f(x+w, y+h);
    glTexCoord2f(0,1); glVertex2f(x, y+h);
    glEnd();
    glDisable(GL_TEXTURE_2D);
    glDeleteTextures(1, &tex);
}

void drawMesh(const Mesh &m, float vx, float vy, float vz) {
    glPushMatrix();
    glTranslatef(vx, vy, vz);
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_COLOR_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, m.verts.data());
    glColorPointer(3, GL_FLOAT, 0, m.cols.data());
    int quadCount = (int)m.verts.size() / 12; // 4 verts per quad, 3 components
    for (int i=0;i<quadCount;++i) {
        glDrawArrays(GL_QUADS, i*4, 4);
    }
    glDisableClientState(GL_COLOR_ARRAY);
    glDisableClientState(GL_VERTEX_ARRAY);
    glPopMatrix();
}
