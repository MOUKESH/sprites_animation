#include "Game.h"
#include<SDL3_image/SDL_image.h>

Game::Game(){
    SDL_Init(SDL_INIT_VIDEO);
    mWindow =SDL_CreateWindow("SpriteAnimator",800,600,0);
    mRenderer=new Renderer(mWindow);
    mUI.Init(mWindow,mRenderer->GetRenderer());
    mIsRunning=true;
    SDL_Surface*surf=SDL_LoadBMP("sprite.bmp");
    mSpriteSheet=SDL_CreateTextureFromSurface(mRenderer->GetRenderer(),surf);
    SDL_DestroySurface(surf);
    mTotalFrames=8;//depend du nombre d'image dans le spritesheet
    int columnns=4;
    int mFramesWidth=185;//largeur d'une case(en pixel)
    int mFramesHeight=215;//hauteur d'une case(en pixel)
    mCurrentFrame=0;
    mFrameSpeed=0.1f;
    mIsPaused=false;
    mTimer=0.0f; 
}
Game::~Game(){
    mUI.CleanUp();
    SDL_DestroyTexture(mSpriteSheet);
    delete mRenderer;
    SDL_DestroyWindow(mwindow);
    SDL_Quit();
}
//====Boucle principale======
void Game::Run{
    Uint64 lastTime = SDL_GetTicks();
    while (mIsRunning){
        SDL_Event e;
        while (SDL_PollEvent(&e)){
            ImGui_ImplSDL3_ProcessEvent(&e);
            if (e.type==SDL_EVENT_QUIT){
                mRunning=false;
            }
        }    
            Uint64 now=SDL_GetTicks();
            float dt=(now-lastTime)/1000.0f;
            lastTime=now;
            Update(dt);
            Render();
    }

}
//=====Update:logique de changement de frame========
void Game::Update(float dt){
    if(!mIsPaused){
        mTimer+=dt;
        if(mTimer>=mFrameSpeed){
          mTimer=0;
          mCurrentFrame=(mCurrentFrame+1)%mTotalFrames;
        }
    }
}
void Game::Render(){
    mRenderer->Clear();
    int column=mCurrentFrame%4;
    int row =mCurrentFrames/4;
    SDL_FRect src;
    src.x=(float)(column*185);
    src.y=(float)(row*215);
    src.w=185;
    src.h=215;
    SDL_FRect dst={300,200,185,215};//zoomer au centre
    if(mSpriteSheet){
        mRenderer->DrawTexture(mSpriteSheet,src,dst);
    }
    mUI.DrawControls(&FrameSpeed,&mIsPaused);
    mRenderer->Present();
}