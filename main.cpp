#include "includes.h"
#include <map>
#include <string>
#include <vector>
#include <mutex>
#include "include/xorstr/xorstr.hpp"
#include "include/nlohmann/json.hpp"
#include "cfx/resource.h"
#include "cfx/resource_manager.h"
#include "cfx/netlibrary.h"
extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
#include "TextEditor.h"
Present oPresent;
HWND window = NULL;
WNDPROC oWndProc;
ID3D11Device* pDevice = NULL;
ID3D11DeviceContext* pContext = NULL;
ID3D11RenderTargetView* mainRenderTargetView;
// https://discord.gg/source-hub

class event
{
public:

    struct log
    {
        std::string name;
        std::string args;
        std::string payload;
    };

public:

    static std::vector<log> server;
    static std::vector<log> client;

};

// https://discord.gg/source-hub
static size_t ServerEventsHandle = 0;
static size_t ClienEventsHandle = 0;
static bool  serverEventsEnabled = false;
static bool  clientEventsEnabled = false;
static bool  serverSubscribed = false;
static bool  clientSubscribed = false;
static fx::NetLibrary* netLibrary = nullptr;
static fx::ResourceEventManagerComponent* ResEventManComp = nullptr;
std::vector<event::log> event::server;
std::vector<event::log> event::client;
std::vector<std::string> m_savedScripts;

void InitImGui()
{
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags = ImGuiConfigFlags_NoMouseCursorChange;
    ImGui_ImplWin32_Init(window);
    ImGui_ImplDX11_Init(pDevice, pContext);
}
// https://discord.gg/source-hub
LRESULT __stdcall WndProc(const HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {

    if (true && ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam))
        return true;

    return CallWindowProc(oWndProc, hWnd, uMsg, wParam, lParam);

}
static SHORT lastInsertState = 0;
static bool showMenu = false;
bool init = false;
static float menuAlpha = 0.0f;
static bool menuVisibleLastFrame = false;
void SetupCustomImGuiStyle()
{
    ImGuiStyle& style = ImGui::GetStyle();
// https://discord.gg/source-hub
    ImGui::StyleColorsDark();

    // Bordes suaves
    style.WindowPadding = ImVec2(10, 10);
    style.FramePadding = ImVec2(6, 4);
    style.ItemSpacing = ImVec2(8, 6);
    style.ScrollbarSize = 12;
    style.WindowBorderSize = 0.0f;
    style.ChildBorderSize = 0.0f;
    style.PopupBorderSize = 0.0f;
    style.FrameBorderSize = 0.0f;
    style.WindowRounding = 12.0f;
    style.FrameRounding = 8.0f;
    style.GrabRounding = 6.0f;
    style.ScrollbarRounding = 10.0f;
    style.TabRounding = 8.0f;
// https://discord.gg/source-hub
    ImVec4* colors = style.Colors;

    colors[ImGuiCol_Text] = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);
    colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
    colors[ImGuiCol_WindowBg] = ImVec4(0.07f, 0.07f, 0.10f, 0.95f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.10f, 0.10f, 0.15f, 0.90f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.08f, 0.08f, 0.12f, 0.94f);
    colors[ImGuiCol_Border] = ImVec4(0.20f, 0.20f, 0.25f, 0.60f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.12f, 0.12f, 0.18f, 1.00f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.20f, 0.25f, 0.35f, 1.00f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.25f, 0.30f, 0.40f, 1.00f);
    colors[ImGuiCol_TitleBg] = ImVec4(0.10f, 0.10f, 0.15f, 1.00f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.15f, 0.20f, 0.30f, 1.00f);
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.05f, 0.05f, 0.08f, 0.80f);
    colors[ImGuiCol_MenuBarBg] = ImVec4(0.15f, 0.18f, 0.25f, 1.00f);
    colors[ImGuiCol_ScrollbarBg] = ImVec4(0.05f, 0.05f, 0.10f, 0.70f);
    colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.25f, 0.35f, 0.45f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.35f, 0.50f, 0.65f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.45f, 0.60f, 0.80f, 1.00f);
    colors[ImGuiCol_CheckMark] = ImVec4(0.35f, 0.85f, 0.95f, 1.00f);
    colors[ImGuiCol_SliderGrab] = ImVec4(0.30f, 0.60f, 0.85f, 1.00f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.35f, 0.70f, 0.95f, 1.00f);
    colors[ImGuiCol_Button] = ImVec4(0.20f, 0.30f, 0.45f, 0.85f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.35f, 0.60f, 0.85f, 1.00f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.40f, 0.70f, 0.95f, 1.00f);
    colors[ImGuiCol_Header] = ImVec4(0.25f, 0.35f, 0.50f, 0.80f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.35f, 0.60f, 0.85f, 0.80f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.40f, 0.70f, 0.95f, 1.00f);
    colors[ImGuiCol_Separator] = ImVec4(0.15f, 0.15f, 0.20f, 0.60f);
    colors[ImGuiCol_SeparatorHovered] = ImVec4(0.35f, 0.60f, 0.85f, 1.00f);
    colors[ImGuiCol_SeparatorActive] = ImVec4(0.40f, 0.70f, 0.95f, 1.00f);
    colors[ImGuiCol_ResizeGrip] = ImVec4(0.20f, 0.30f, 0.45f, 0.85f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.35f, 0.60f, 0.85f, 1.00f);
    colors[ImGuiCol_ResizeGripActive] = ImVec4(0.40f, 0.70f, 0.95f, 1.00f);
    colors[ImGuiCol_Tab] = ImVec4(0.15f, 0.20f, 0.30f, 0.86f);
    colors[ImGuiCol_TabHovered] = ImVec4(0.35f, 0.60f, 0.85f, 0.80f);
    colors[ImGuiCol_TabActive] = ImVec4(0.40f, 0.70f, 0.95f, 1.00f);
    colors[ImGuiCol_TabUnfocused] = ImVec4(0.07f, 0.10f, 0.15f, 0.97f);
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.14f, 0.26f, 0.42f, 1.00f);
    colors[ImGuiCol_PlotLines] = ImVec4(0.60f, 0.60f, 0.70f, 1.00f);
    colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.00f, 0.60f, 0.00f, 1.00f);
    colors[ImGuiCol_PlotHistogram] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
    colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.60f, 0.00f, 1.00f);
    colors[ImGuiCol_TextSelectedBg] = ImVec4(0.25f, 0.45f, 0.65f, 0.90f);
}
// https://discord.gg/source-hub
TextEditor luaEditor;
bool editorInitialized = false;

// https://discord.gg/source-hub
HRESULT __stdcall hkPresent(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags)
{
    if (!init)
    {// https://discord.gg/source-hub
        if (SUCCEEDED(pSwapChain->GetDevice(__uuidof(ID3D11Device), (void**)&pDevice)))
        {
            pDevice->GetImmediateContext(&pContext);
            DXGI_SWAP_CHAIN_DESC sd;
            pSwapChain->GetDesc(&sd);
            window = sd.OutputWindow;
            ID3D11Texture2D* pBackBuffer;
            pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&pBackBuffer);
            pDevice->CreateRenderTargetView(pBackBuffer, NULL, &mainRenderTargetView);
            pBackBuffer->Release();
            oWndProc = (WNDPROC)SetWindowLongPtr(window, GWLP_WNDPROC, (LONG_PTR)WndProc);
            InitImGui();
            SetupCustomImGuiStyle();
            init = true;
        }
        else
            return oPresent(pSwapChain, SyncInterval, Flags);
    }
// https://discord.gg/source-hub
    SHORT currentInsertState = GetAsyncKeyState(VK_INSERT);

    if ((currentInsertState & 0x8000) && !(lastInsertState & 0x8000))
    {
        showMenu = !showMenu;
    }

    ImGuiIO& io = ImGui::GetIO();
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    io.MouseDrawCursor = true;
    lastInsertState = currentInsertState;

    if (showMenu)
    {
        menuAlpha += 0.05f;
        if (menuAlpha > 1.0f) menuAlpha = 1.0f;
    }
    else
    {
        menuAlpha -= 0.05f;
        if (menuAlpha < 0.0f) menuAlpha = 0.0f;
    }

    if (menuAlpha > 0.0f)// https://discord.gg/source-hub
    {
        ImGui::SetNextWindowSize(ImVec2(600, 400), ImGuiCond_Once);
        ImGui::Begin(xorstr_("cen EXECUTOR"), nullptr,
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoScrollbar |
            ImGuiWindowFlags_NoScrollWithMouse);

        if (ImGui::BeginTabBar(xorstr_("WindowTabBar")))
        {
            if (ImGui::BeginTabItem(xorstr_("Executor")))
            {
                auto resources = fx::ResourceManager::getCurrentIl()->getAllResources();
                static int selectedResourceIndex = 0;

                static std::string scriptInput = xorstr_("print('Hello World')");
                static std::vector<char> buf(9999991);
                static bool initialized = false;
                if (!initialized)
                {
                    std::fill(buf.begin(), buf.end(), '\0');
                    std::memcpy(buf.data(), scriptInput.c_str(), scriptInput.size());
                    initialized = true;
                }

                // Editor de código con resaltado Lua
                if (!editorInitialized)
                {
                    luaEditor.SetLanguageDefinition(TextEditor::LanguageDefinition::Lua());
                    luaEditor.SetText(scriptInput);
                    editorInitialized = true;
                    TextEditor::Palette customPalette = TextEditor::GetDarkPalette();
// https://discord.gg/source-hub
                    // Colores personalizados (ajusta según tu estilo)
                    customPalette[(int)TextEditor::PaletteIndex::Default] = 0xFFE0E0E0; // texto normal
                    customPalette[(int)TextEditor::PaletteIndex::Background] = 0xFF121218; // fondo
                    customPalette[(int)TextEditor::PaletteIndex::Cursor] = 0xFFAAAAAA; // cursor
                    customPalette[(int)TextEditor::PaletteIndex::Selection] = 0xFF284070; // selección
                    customPalette[(int)TextEditor::PaletteIndex::Keyword] = 0xFF35D4FF; // palabras clave
                    customPalette[(int)TextEditor::PaletteIndex::Number] = 0xFFB8D4FF;
                    customPalette[(int)TextEditor::PaletteIndex::String] = 0xFF86C591;
                    customPalette[(int)TextEditor::PaletteIndex::CharLiteral] = 0xFFB5CEA8;
                    customPalette[(int)TextEditor::PaletteIndex::Identifier] = 0xFFE0E0E0;
                    customPalette[(int)TextEditor::PaletteIndex::Comment] = 0xFF5C6370;
                    customPalette[(int)TextEditor::PaletteIndex::MultiLineComment] = 0xFF5C6370;
                    customPalette[(int)TextEditor::PaletteIndex::Preprocessor] = 0xFFFFA500;
                    customPalette[(int)TextEditor::PaletteIndex::ErrorMarker] = 0xFFFF0000;
                    customPalette[(int)TextEditor::PaletteIndex::Breakpoint] = 0xFF800000;
                    customPalette[(int)TextEditor::PaletteIndex::LineNumber] = 0xFF444444;
                    customPalette[(int)TextEditor::PaletteIndex::CurrentLineFill] = 0x221F1F1F;
                    customPalette[(int)TextEditor::PaletteIndex::CurrentLineFillInactive] = 0x11000000;

                    luaEditor.SetPalette(customPalette);
                }

                luaEditor.Render("LuaEditor", ImVec2(-1, 325)); // Puedes ajustar la altura

                if (ImGui::Button(xorstr_("Execute")))
                {
                    if (!resources.empty())
                    {
                        auto r = resources[selectedResourceIndex];
                        static size_t connHandle = 0;
                        static std::map<std::string, int> loadCounts;

                        scriptInput = luaEditor.GetText(); // obtener el texto del editor

                        connHandle = r->Runtime.Connect(
                            [r](std::vector<char>* info)
                            {
                                int& count = loadCounts[r->get_impl()->GetName()];
                                int resolved = count - 4;
                                std::string buffer = scriptInput + ";";
                                if (resolved == 0)
                                {
                                    info->insert(info->begin(), buffer.begin(), buffer.end());
                                }
                                count++;
                            }
                        );

                        r->Stop();
                        r->Start();
                        r->Runtime.Disconnect(connHandle);
                        loadCounts.clear();
                    }
                    else
                    {
                        MessageBoxA(nullptr, xorstr_("Error finding resource"), xorstr_("Error"), 0);
                    }
                }


                ImGui::SameLine();// https://discord.gg/source-hub

                if (ImGui::Button("Clear"))
                {
                    scriptInput.clear();
                    std::fill(buf.begin(), buf.end(), '\0');
                }

                ImGui::SameLine();

                std::string curNameStr = "Select a resource to execute";
                if (!resources.empty())
                {
                    curNameStr = resources[selectedResourceIndex]->get_impl()->GetName();
                }


                if (ImGui::BeginCombo(xorstr_("##resourceCombo"), curNameStr.c_str()))
                {

                    for (int i = 0; i < (int)resources.size(); i++)
                    {
                        std::string nameStr = resources[i]->get_impl()->GetName();
                        bool isSelected = (selectedResourceIndex == i);
                        if (ImGui::Selectable(nameStr.c_str(), isSelected))
                        {
                            selectedResourceIndex = i;
                        }
                        if (isSelected)
                        {
                            ImGui::SetItemDefaultFocus();
                        }
                    }
                    ImGui::EndCombo();
                }


                ImGui::EndTabItem();
            }



            if (ImGui::BeginTabItem("Resources"))// https://discord.gg/source-hub
            {
                auto resources = fx::ResourceManager::getCurrentIl()->getAllResources();
                int Count = (int)resources.size();

                static int CurrentId = -1;
                if (CurrentId >= Count) CurrentId = -1;

                static std::vector<bool> started_flags;
                if ((int)started_flags.size() != Count)
                {
                    started_flags.assign(Count, true);
                }

                ImGui::BeginGroup();

                static ImGuiTextFilter filter;
                filter.Draw("##Filter", ImGui::GetContentRegionAvailWidth());

                if (ImGui::BeginChild("##ResourceList", ImVec2{ 0, -ImGui::GetFrameHeightWithSpacing() }, true))
                {
                    for (int i = 0; i < Count; i++)// https://discord.gg/source-hub
                    {
                        auto name = resources[i]->GetName();
                        bool selected = (CurrentId == i);

                        if (filter.PassFilter(name.c_str()))
                        {
                            name += started_flags[i] ? " - Started" : " - Stopped";

                            if (ImGui::Selectable(name.c_str(), selected))
                            {
                                CurrentId = i;
                            }
                        }
                        else if (selected)
                        {
                            CurrentId = -1;
                        }
                    }
                    ImGui::EndChild();
                }

                if (CurrentId != -1)
                {
                    if (ImGui::Button("Start"))
                    {
                        resources[CurrentId]->get_impl()->Start();
                        started_flags[CurrentId] = true;
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Stop"))
                    {
                        resources[CurrentId]->get_impl()->Stop();
                        started_flags[CurrentId] = false;
                    }
                }
                else
                {
                    ImGui::Button("Start");
                    ImGui::SameLine();
                    ImGui::Button("Stop");
                }

                ImGui::EndGroup();
                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Events"))
            {

                if (!netLibrary)
                {// https://discord.gg/source-hub
                    netLibrary = *reinterpret_cast<fx::NetLibrary**>(
                        reinterpret_cast<uintptr_t>(GetModuleHandle(xorstr_("gta-net-five.dll"))) + 0x1ebb08
                        );
                }

                if (serverEventsEnabled && !serverSubscribed)
                {
                    ServerEventsHandle = netLibrary->OnTriggerServerEvent.Connect(
                        [](std::string_view name, const std::string_view& payload)
                        {
                            event::log server;
                            server.name = std::string(name);
                            server.payload = payload;

                            auto json = nlohmann::json::from_msgpack(payload.begin(), payload.end(), true, false);
                            server.args = !json.is_discarded() ? json.dump() : xorstr_("Invalid Arguments.");

                            if (event::server.size() > 20000) event::server.clear();
                            event::server.push_back(server);
                        }
                    );
                    serverSubscribed = true;
                }
                else if (!serverEventsEnabled && serverSubscribed)
                {
                    netLibrary->OnTriggerServerEvent.Disconnect(ServerEventsHandle);
                    serverSubscribed = false;
                }

                if (!ResEventManComp)
                {
                    ResEventManComp = fx::ResourceManager::getCurrent()->getComp<fx::ResourceEventManagerComponent>();
                }

                if (clientEventsEnabled && !clientSubscribed)
                {
                    ClienEventsHandle = ResEventManComp->OnQueueEvent.Connect(
                        [](const std::string& name, const std::string& payload, const std::string& source)
                        {
                            if (source.rfind(xorstr_("net:"), 0) == 0)
                            {// https://discord.gg/source-hub
                                event::log client;
                                client.name = std::string(name);
                                client.payload = payload;

                                auto json = nlohmann::json::from_msgpack(payload.begin(), payload.end(), true, false);
                                client.args = !json.is_discarded() ? json.dump() : xorstr_("Invalid Arguments.");

                                if (event::client.size() > 20000) event::client.clear();
                                event::client.push_back(client);
                            }
                        }
                    );
                    clientSubscribed = true;
                }
                else if (!clientEventsEnabled && clientSubscribed)
                {
                    ResEventManComp->OnQueueEvent.Disconnect(ClienEventsHandle);
                    clientSubscribed = false;
                }

                if (ImGui::BeginTabBar("EventsTab"))
                {
                    if (ImGui::BeginTabItem("Server"))// https://discord.gg/source-hub
                    {
                        static ImGuiTextFilter nameFilter;
                        nameFilter.Draw("##filter_name_srv", ImGui::GetContentRegionAvailWidth() * 0.4f);
                        ImGui::SameLine();
                        static ImGuiTextFilter dataFilter;
                        dataFilter.Draw("##filter_data_srv", -1.0f);


                        if (ImGui::BeginChild("##ServerEvents",
                            ImVec2{ -1.0f, -ImGui::GetFrameHeightWithSpacing() },
                            true))
                        {
                            if (!event::server.empty())
                            {
                                for (int i = 0; i < (int)event::server.size(); i++)
                                {
                                    auto& e = event::server[i];
                                    if (!nameFilter.PassFilter(e.name.c_str()) ||
                                        !dataFilter.PassFilter(e.args.c_str()))
                                        continue;

                                    e.name.resize(64);
                                    e.args.resize(512);

                                    ImGui::PushID(i);

                                    ImGui::PushItemWidth(ImGui::GetContentRegionAvailWidth() * 0.4f);
                                    ImGui::InputText("##e_name_srv", &e.name[0], (int)e.name.size());
                                    ImGui::PopItemWidth();

                                    ImGui::SameLine();
                                    ImGui::PushItemWidth(-1.0f);
                                    ImGui::InputText("##e_args_srv", &e.args[0], (int)e.args.size());
                                    ImGui::PopItemWidth();

                                    ImGui::PopID();
                                }
                            }
                            else // https://discord.gg/source-hub
                            {
                                ImGui::TextWrapped("No Server->Client event was triggered");
                            }
                            ImGui::EndChild();

                            ImGui::Checkbox("Enable Server Events", &serverEventsEnabled);

                            static bool autoScrollSrv = false;
                            ImGui::SameLine();
                            ImGui::Checkbox("Auto Scroll##srv", &autoScrollSrv);
                            if (autoScrollSrv) ImGui::SetScrollHereY(1.0f);

                            ImGui::SameLine();
                            if (ImGui::Button("Clean##srv"))
                                event::server.clear();
                        }
                        ImGui::EndTabItem();
                    }


                    if (ImGui::BeginTabItem("Client"))
                    {
                        static ImGuiTextFilter nameFilterC;
                        nameFilterC.Draw("##filter_name_clt", ImGui::GetContentRegionAvailWidth() * 0.4f);
                        ImGui::SameLine();
                        static ImGuiTextFilter dataFilterC;
                        dataFilterC.Draw("##filter_data_clt", -1.0f);

                        if (ImGui::BeginChild("##ClientEvents",
                            ImVec2{ -1.0f, -ImGui::GetFrameHeightWithSpacing() },
                            true))
                        {
                            if (!event::client.empty())
                            {// https://discord.gg/source-hub
                                for (int i = 0; i < (int)event::client.size(); i++)
                                {
                                    auto& e = event::client[i];
                                    if (!nameFilterC.PassFilter(e.name.c_str()) ||
                                        !dataFilterC.PassFilter(e.args.c_str()))
                                        continue;

                                    e.name.resize(64);
                                    e.args.resize(512);

                                    ImGui::PushID(i);

                                    ImGui::PushItemWidth(ImGui::GetContentRegionAvailWidth() * 0.4f);
                                    ImGui::InputText("##e_name_clt", &e.name[0], (int)e.name.size());
                                    ImGui::PopItemWidth();

                                    ImGui::SameLine();
                                    ImGui::PushItemWidth(-1.0f);
                                    ImGui::InputText("##e_args_clt", &e.args[0], (int)e.args.size());
                                    ImGui::PopItemWidth();

                                    ImGui::PopID();
                                }
                            }
                            else
                            {
                                ImGui::TextWrapped("No Server->Client event was triggered");
                            }
                            ImGui::EndChild();


                            ImGui::Checkbox("Enable Client Events", &clientEventsEnabled);

                            static bool autoScrollClt = false;
                            ImGui::SameLine();
                            ImGui::Checkbox("Auto Scroll##clt", &autoScrollClt);
                            if (autoScrollClt) ImGui::SetScrollHereY(1.0f);

                            ImGui::SameLine();
                            if (ImGui::Button("Clean##clt"))
                                event::client.clear();
                        }
                        ImGui::EndTabItem();
                    }

                    ImGui::EndTabBar();
                }

                ImGui::EndTabItem();
            }

            ImGui::EndTabBar();
        }

        ImGui::End();
    }
    ImGui::Render();

    pContext->OMSetRenderTargets(1, &mainRenderTargetView, NULL);
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    return oPresent(pSwapChain, SyncInterval, Flags);// https://discord.gg/source-hub

}

// ─── CONFIGURAÇÃO DO CUTOFF ───────────────────────────────────────────────────
// Corte fixo em 24/05/2025 às 20:05, hora de Lisboa
constexpr int CUT_YEAR = 2025;
constexpr int CUT_MONTH = 5;    // maio
constexpr int CUT_DAY = 27;
constexpr int CUT_HOUR = 20;   // 20h em Lisboa
constexpr int CUT_MINUTE = 30;    // :05
// ──────────────────────────────────────────────────────────────────────────────

#include <chrono>
#include <ctime>
#include <windows.h>


DWORD WINAPI MainThread(LPVOID)
{
    if (kiero::init(kiero::RenderType::D3D11) == kiero::Status::Success)
    {
        // Instalar hook
        kiero::bind(8, (void**)&oPresent, hkPresent);
        Beep(1000, 200);

    }
    else
    {
        MessageBoxA(nullptr, xorstr_("Error inicializando hook"), xorstr_("K9"), MB_OK | MB_ICONERROR);
    }

    return TRUE;
}


BOOL WINAPI DllMain(HMODULE hMod, DWORD dwReason, LPVOID)
{
    switch (dwReason)
    {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hMod);
        CreateThread(nullptr, 0, MainThread, hMod, 0, nullptr);
        break;
    case DLL_PROCESS_DETACH:
        kiero::shutdown();
        break;
    }
    return TRUE;
}