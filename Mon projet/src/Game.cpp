#include "Game.h"
#include<SDL3/SDL.h>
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
    mColumns=4;
    mFrameWidth=185;//largeur d'une case(en pixel)
    mFrameHeight=215;//hauteur d'une case(en pixel)
    mCurrentFrame=0;
    mFrameSpeed=0.1f;
    mIsPaused=false;
    mTimer=0.0f; 
}
Game::~Game(){
    mUI.CleanUp();
    SDL_DestroyTexture(mSpriteSheet);
    delete mRenderer;
    SDL_DestroyWindow(mWindow);
    SDL_Quit();
}
//====Boucle principale======
void Game::Run(){
    Uint64 lastTime = SDL_GetTicks();
    while (mIsRunning){
        SDL_Event e;
        while (SDL_PollEvent(&e)){
            ImGui_ImplSDL3_ProcessEvent(&e);
            if (e.type==SDL_EVENT_QUIT){
                mIsRunning=false;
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
    int mColumn=mCurrentFrame%mColumns;
    int row =mCurrentFrame/mColumns;
    SDL_FRect src;
    src.x=(float)(mColumns*mFrameWidth);
    src.y=(float)(row*mFrameHeight);
    src.w=(float)mFrameWidth;
    src.h=(float)mFrameHeight;
    SDL_FRect dst={300,200,185,215};//zoomer au centre
    if(mSpriteSheet){
        mRenderer->DrawTexture(mSpriteSheet,src,dst);
    }
    mUI.DrawControls(&mFrameSpeed,&mIsPaused);
    mRenderer->Present();
}