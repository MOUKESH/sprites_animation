#include "UI.h"

void UI::Init(SDL_Window*win,SDL_Renderer*ren){
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplSDL3_InitForSDLRenderer(win,ren);
    ImGui_ImplSDLRenderer3_Init(ren);
}
void UI::CleanUp(){
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}
void UI::DrawControls(float*speed,bool*pause){
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    ImGui::Begin("Sprite Animator-controls");
    ImGui::SliderFloat("Vitesse Anim",speed,0.01f,0.5f);
    ImGui::Checkbox("Pause",pause);
    ImGui::End();
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(),nullptr);
}