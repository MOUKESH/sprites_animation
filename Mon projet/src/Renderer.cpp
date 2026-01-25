#include "Renderer.h"

Renderer::Renderer(SDL_Window*window){
    mRenderer= SDL_CreateRenderer(window,NULL);
}
Renderer::~Renderer(){
    SDL_DestroyRenderer(mRenderer);
}
SDL_Renderer*Renderer::GetRenderer(){
    return mRenderer;
}
void Renderer::Clear(){
    SDL_SetRenderDrawColor(mRenderer,0,0,0,255);
    SDL_RenderClear(mRenderer);
}
void Renderer::Present(){
    SDL_RenderPresent(mRenderer);
}
void Renderer::DrawTexture(SDL_Texture*tex,SDL_FRect src,SDL_FRect dst){
    SDL_RenderTexture(mRenderer,tex,&src,&dst);
}