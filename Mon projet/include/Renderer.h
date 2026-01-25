#ifndef RENDERER_H
#define RENDERER_H

#include <SDL3/SDL.h>

class Renderer {
    private:
        SDL_Renderer*mRenderer;
    public :
         Renderer(SDL_Window*window);
         ~Renderer();
         SDL_Renderer* GetRenderer();
         void Clear();
         void Present();
         void DrawTexture(SDL_Texture*tex,SDL_FRect src,SDL_FRect dst);    
};
#endif
