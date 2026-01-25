#ifndef GAME_H
#define GAME_H
#include <SDL3/SDL.h>
#include "Renderer.h"
#include "UI.h"

class Game{
    private:
        bool mIsRunning;
        SDL_Window*mWindow;
        Renderer*mRenderer;
        UI mUI;
        SDL_Texture*mSpriteSheet;
        int mCurrentFrame;
        int mTotalFrames;
        int mColumns;
        int mFrameWidth;
        int mFrameHeight;
        float mTimer;
        float mFrameSpeed;
        bool mIsPaused;
    public:
        Game();
        ~Game();
        void Run();
        void Update(float dt);
        void Render();    
}