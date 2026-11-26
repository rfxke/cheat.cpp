#include <windows.h>
#include <d3d11.h>
#include <imgui.h>
#include <imgui_impl_dx11.h>
#include <imgui_impl_win32.h>
#include <vector>
#include <string>

bool bMenuOpen = true;
bool bESP = true, bAimbot = false, bSilentAim = true, bFly = false, bNoclip = false;
float fov = 200.0f, smooth = 1.0f;

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

void RenderMenu() {
if (!bMenuOpen) return;
ImGui::SetNextWindowSize(ImVec2(600, 500), ImGuiCond_FirstUseEver);
ImGui::Begin("ROB RUN | TEAM 313 VIP", &bMenuOpen, ImGuiWindowFlags_NoCollapse);

if (ImGui::BeginTabBar("Tabs")) {
    if (ImGui::BeginTabItem("Player ESP")) {
        ImGui::Checkbox("Enable ESP", &bESP);
        ImGui::Checkbox("Fly Mode", &bFly);
        ImGui::Checkbox("Noclip", &bNoclip);
        ImGui::EndTabItem();
    }
    if (ImGui::BeginTabItem("Aimbot")) {
        ImGui::Checkbox("Silent Aim (ALT)", &bSilentAim);
        ImGui::Checkbox("Aimbot", &bAimbot);
        ImGui::SliderFloat("FOV", &fov, 30.0f, 600.0f);
        ImGui::SliderFloat("Smoothing", &smooth, 0.0f, 25.0f);
        ImGui::EndTabItem();
    }
    if (ImGui::BeginTabItem("Weapon")) {
        ImGui::Checkbox("No Recoil", &bNoRecoil);
        ImGui::Checkbox("No Spread", &bNoSpread);
        ImGui::EndTabItem();
    }
    ImGui::EndTabBar();
}
ImGui::End();
}

typedef HRESULT(__stdcall* Present_t)(IDXGISwapChain*, UINT, UINT);
Present_t oPresent;

HRESULT __stdcall hkPresent(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags) {
static bool init = false;
if (!init) {
// كود تهيئة ImGui هنا
init = true;
}
if (GetAsyncKeyState(VK_INSERT) & 1) bMenuOpen = !bMenuOpen;

ImGui_ImplDX11_NewFrame();
ImGui_ImplWin32_NewFrame();
ImGui::NewFrame();

RenderMenu();
// كود رسم ESP هنا

ImGui::Render();
ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
return oPresent(pSwapChain, SyncInterval, Flags);
}

DWORD WINAPI MainThread(LPVOID lpReserved) {
while (true) {
// كود تحديث اللاعبين والاوفستات هنا
Sleep(10);
}
return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
if (ul_reason_for_call == DLL_PROCESS_ATTACH) {
DisableThreadLibraryCalls(hModule);
CreateThread(nullptr, 0, MainThread, nullptr, 0, nullptr);
}
return TRUE;
}
