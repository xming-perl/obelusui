//============ Copyright ImMagic, All rights reserved ============//
//
// Purpose: 
//
//================================================================//

#include "Menu.h"
#include "Texture.h"

// Dear ImGui
#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"

// Dear ImGui - Backends
#include "imgui/backends/imgui_impl_dx11.h"
#include "imgui/backends/imgui_impl_win32.h"

// Dear ImGui - Misc
#include "imgui/misc/imgui_freetype.h"

// Dear ImGui - Addons
#include "imgui/addons/imgui_addons.h"

// Resources - Fonts
#include "Resources/Fonts/font_fs_tahoma.h"

// Project Definitions
#define PROJECT_NAME    "obelus"

bool Menu::Initialize(HWND hWnd, ID3D11Device* pDevice, ID3D11DeviceContext* pDeviceContext)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiStyle& style = ImGui::GetStyle();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    io.IniFilename = nullptr;   // Disable INI File
    
    // Setup Dear ImGui default style
    ImGui::StyleColorsDark();
    
    // Custom styles
    style.WindowRounding    = 0;
    style.ChildRounding     = 0;
    style.FrameRounding     = 0;
    style.PopupRounding     = 0;
    style.ScrollbarRounding = 0;
    style.GrabRounding      = 0;

    style.ButtonTextAlign   = ImVec2(0.5f, 0.5f);
    
    style.ScrollbarPadding  = 2.0f;
	style.CellPadding       = ImVec2(0.0f, 2.0f); // used for checkbox
    style.FramePadding      = ImVec2(6.0f, 4.0f);
    style.WindowPadding     = ImVec2(11.0f, 11.0f); // 15.0f for popup/group
    style.ChildPadding      = ImVec2(16.0f, 16.0f);
    style.ItemSpacing       = ImVec2(6.0f, 6.0f);
    style.ItemInnerSpacing  = ImVec2(10.0f, 5.0f); // used for child

    style.WindowBorderSize  = 1;
    style.FrameBorderSize   = 1;
    style.PopupBorderSize   = 1;
    style.ChildBorderSize   = 1;

    style.ScrollbarSize     = 7.0f;
    style.GrabMinSize       = 6.0f;
    style.DisabledAlpha     = 0.5f;

    // Custom colors
    style.Colors[ImGuiCol_WindowBg]             = ImAdd::HexToColorVec4(0x0c0c0c);
    style.Colors[ImGuiCol_ChildBg]              = ImAdd::HexToColorVec4(0x131313);
    style.Colors[ImGuiCol_PopupBg]              = ImAdd::HexToColorVec4(0x191919);
    style.Colors[ImGuiCol_MenuBarBg]            = ImAdd::HexToColorVec4(0x0d0d0d); // used for parent decoration window

    style.Colors[ImGuiCol_Border]               = ImAdd::HexToColorVec4(0x292929);
    style.Colors[ImGuiCol_BorderShadow]         = ImAdd::HexToColorVec4(0x000000);
    style.Colors[ImGuiCol_Separator]            = style.Colors[ImGuiCol_Border];

    style.Colors[ImGuiCol_Text]                 = ImAdd::HexToColorVec4(0xb4b4b4);
    style.Colors[ImGuiCol_TextDisabled]         = ImAdd::HexToColorVec4(0x8c8c8c);
    
    style.Colors[ImGuiCol_Header]               = ImAdd::HexToColorVec4(0xaa55eb);
    style.Colors[ImGuiCol_HeaderHovered]        = ImAdd::HexToColorVec4(0xb85bff);
    style.Colors[ImGuiCol_HeaderActive]         = ImAdd::HexToColorVec4(0x65338d);

    style.Colors[ImGuiCol_ScrollbarBg]          = ImAdd::HexToColorVec4(0x2d2d2d);
    style.Colors[ImGuiCol_ScrollbarGrab]        = ImAdd::HexToColorVec4(0x414141);
    style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImAdd::HexToColorVec4(0x434343);
    style.Colors[ImGuiCol_ScrollbarGrabActive]  = ImAdd::HexToColorVec4(0x3f3f3f);

    style.Colors[ImGuiCol_SliderGrab]           = style.Colors[ImGuiCol_Header];
    style.Colors[ImGuiCol_SliderGrabActive]     = style.Colors[ImGuiCol_HeaderActive];

    style.Colors[ImGuiCol_TextSelectedBg]       = style.Colors[ImGuiCol_Header];
    style.Colors[ImGuiCol_TextSelectedBg].w     = 0.3f;

    style.Colors[ImGuiCol_FrameBg]              = ImAdd::HexToColorVec4(0x3f3f3f);
    style.Colors[ImGuiCol_FrameBgHovered]       = ImAdd::HexToColorVec4(0x414141);
    style.Colors[ImGuiCol_FrameBgActive]        = ImAdd::HexToColorVec4(0x3d3d3d);
    style.Colors[ImGuiCol_FrameBgShadow]        = ImColor(0, 0, 0, 150);

    style.Colors[ImGuiCol_Button]               = ImAdd::HexToColorVec4(0x191919);
    style.Colors[ImGuiCol_ButtonHovered]        = ImAdd::HexToColorVec4(0x1c1c1c);
    style.Colors[ImGuiCol_ButtonActive]         = ImAdd::HexToColorVec4(0x161616);

    style.Colors[ImGuiCol_ButtonShadow]         = ImColor(0, 0, 0, 0);

    style.Colors[ImGuiCol_Tab]                  = ImAdd::HexToColorVec4(0x282828);
    style.Colors[ImGuiCol_TabHovered]           = ImAdd::HexToColorVec4(0x282828);
    style.Colors[ImGuiCol_TabActive]            = ImAdd::HexToColorVec4(0x282828);

    // Setup Font
    ImFontConfig font_cfg_main;
    font_cfg_main.FontLoaderFlags = ImGuiFreeTypeBuilderFlags_Monochrome | ImGuiFreeTypeBuilderFlags_MonoHinting;
    font_cfg_main.GlyphOffset = { 0.0f, -1.0f };
    font_cfg_main.SizePixels = 12.0f;
	io.Fonts->AddFontFromMemoryCompressedTTF(font_fs_tahoma_compressed_data, font_fs_tahoma_compressed_size, font_cfg_main.SizePixels, &font_cfg_main);

    // Initialize Dear ImGui - WIN32
    if (!ImGui_ImplWin32_Init(hWnd)) return false;

    // Initialize Dear ImGui - DX11
    if (!ImGui_ImplDX11_Init(pDevice, pDeviceContext)) return false;

    // Disable mouse changes
    io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;

    m_bInitialized = true;

    return true;
}

void Menu::Render()
{
    if (!m_bInitialized) return;

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
    {
        DrawMenu();
		ImGui::ShowDemoWindow();
    }
    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

void Menu::DrawMenu()
{
    ImGuiStyle& style = ImGui::GetStyle();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    ImGui::SetNextWindowSize(ImVec2(516, 563), ImGuiCond_Once);
    ImGui::SetNextWindowPos(io.DisplaySize / 2, ImGuiCond_Once, ImVec2(0.5f, 0.5f));

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
    bool main_window = ImGui::Begin("ImMagic - Menu", (bool*)0, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoResize);
    ImGui::PopStyleVar(2);

    ImRect window_bb(ImGui::GetCurrentWindow()->Rect());

    if (main_window)
    {
        if (ImGui::GetCurrentWindow()->Flags & ImGuiWindowFlags_NoBackground)
        {
            ImGuiWindow* window = ImGui::GetCurrentWindow();

			window->DrawList->AddRectFilled(window_bb.Min, window_bb.Max, ImGui::GetColorU32(ImGuiCol_WindowBg));

            if (style.WindowBorderSize > 0.0f)
            {
                window->DrawList->AddRect(window_bb.Min, window_bb.Max, ImGui::GetColorU32(ImGuiCol_BorderShadow), 0, 0, style.WindowBorderSize);
                window->DrawList->AddRect(window_bb.Min + ImVec2(style.WindowBorderSize, style.WindowBorderSize), window_bb.Max - ImVec2(style.WindowBorderSize, style.WindowBorderSize), ImGui::GetColorU32(ImGuiCol_Border), 0, 0, style.WindowBorderSize);
            }
        }

        ImGui::SetCursorScreenPos(window_bb.Min + ImVec2(style.WindowPadding.x, style.WindowPadding.y - style.WindowBorderSize * 2.0f));
        if (ImGui::BeginChild("content", ImGui::GetContentRegionAvail() - style.WindowPadding, ImGuiChildFlags_None, ImGuiWindowFlags_NoBackground))
        {
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 3));
            ImGui::TextColored(style.Colors[ImGuiCol_Header], PROJECT_NAME);
            ImGui::SameLine();
			ImGui::TextDisabled("  |  %s", __DATE__);
            ImGui::PopStyleVar();
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 1));
            ImGui::PushStyleColor(ImGuiCol_Separator, style.Colors[ImGuiCol_Header]);
            ImGui::Separator();
            ImGui::PopStyleColor();
            ImGui::PopStyleVar();
            ImGui::PushStyleColor(ImGuiCol_Separator, style.Colors[ImGuiCol_HeaderActive]);
            ImGui::Separator();
            ImGui::PopStyleColor();

            static int selected_tab_index = 2;
            const std::vector<const char*> tabs = { "aimbot", "antiaim", "visuals", "misc", "config", "skins" };

            ImGui::SetCursorPosY(ImGui::GetFontSize() + style.ItemSpacing.y +style.WindowBorderSize * 4.0f);
            if (ImGui::BeginChild("main_content", ImVec2(0, 0), ImGuiChildFlags_None, ImGuiWindowFlags_NoBackground))
            {
                if (!tabs.empty())
                {
                    ImGui::PushStyleColor(ImGuiCol_ChildBg, style.Colors[ImGuiCol_BorderShadow]);
                    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(style.WindowBorderSize, style.WindowBorderSize));
                    if (ImGui::BeginChild("tabs", ImVec2(0, ImGui::GetFontSize() + style.FramePadding.y * 4.0f + style.WindowBorderSize * 2.0f), ImGuiChildFlags_AlwaysUseWindowPadding))
                    {
                        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, style.WindowPadding);
                        
                        for (int i = 0; i < tabs.size(); i++)
                        {
                            ImVec2 tab_size = ImGui::GetContentRegionAvail();
                            if (i != (tabs.size() - 1))
                                tab_size.x = ImTrunc((ImGui::GetWindowWidth() - style.ItemSpacing.x * (tabs.size() - 1) - style.WindowPadding.x * 2.0f) / tabs.size());

                            if (ImAdd::Tab(tabs[i], selected_tab_index == i, tab_size))
                            {
                                selected_tab_index = i;
                            }

                            if (i < (tabs.size() - 1)) ImGui::SameLine();
                        }

                        ImGui::PopStyleVar();
                    }
                    ImGui::EndChild();
                    ImGui::PopStyleVar();
                    ImGui::PopStyleColor();
                }

                ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, style.WindowPadding + style.FramePadding);
                bool tabs_content = ImAdd::BeginChild("tabs_content", ImGui::GetContentRegionAvail(), false);
                ImGui::PopStyleVar();

                if (tabs_content)
                {
					ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(style.WindowPadding.x, style.WindowPadding.y + style.WindowBorderSize * 2.0f));

                    float group_width = ImTrunc((ImGui::GetContentRegionAvail().x - style.ItemSpacing.x) / 2);
                    float group_height = ImTrunc((ImGui::GetContentRegionAvail().y - style.ItemSpacing.y) / 2); // used for testing only

                    if (selected_tab_index == 0)
                    {
                        
                    }
                    else if (selected_tab_index == 1)
                    {

                    }
                    else if (selected_tab_index == 2)
                    {
                        ImGui::BeginGroup();
                        if (ImAdd::BeginChild("players", ImVec2(group_width, ImGui::GetFontSize() * 10.5f - style.CellPadding.y * 2 + ImGui::GetFrameHeight() + style.ItemInnerSpacing.y * 10 + style.ChildPadding.y * 2)))
                        {
                            static bool bounding_box = true;
                            static bool name = true;
                            static bool weapon = true;
                            static bool weapon_icon = true;
                            static bool ammo = true;
                            static bool health = true;
                            static bool flags = true;
                            static ImMultiComboItems flags_value = {
                                { "alive", false },
                                { "visible", true },
                                { "enemy only", true }
                            };
                            static bool glow = true;
                            static bool dormant = false;
                            static int dormant_value = 5;

                            static ImVec4 col_bounding_box = ImVec4(1, 1, 1, 1);
                            static ImVec4 col_name = ImVec4(1, 1, 1, 1);
                            static ImVec4 col_weapon = ImVec4(1, 1, 1, 1);
                            static ImVec4 col_weapon_icon = ImVec4(1, 1, 1, 1);
                            static ImVec4 col_ammo = ImAdd::HexToColorVec4(0xa239d1);
                            static ImVec4 col_glow = ImAdd::HexToColorVec4(0x8339d1);

                            ImAdd::CheckBox("bounding box", &bounding_box);
                            ImGui::SameLine(ImGui::GetCursorPosX() + ImGui::CalcItemWidth() - ImAdd::GetColorEditorWidth());
                            ImAdd::ColorEditor("##bounding box", (float*)&col_bounding_box, false);

                            ImAdd::CheckBox("name", &name);
                            ImGui::SameLine(ImGui::GetCursorPosX() + ImGui::CalcItemWidth() - ImAdd::GetColorEditorWidth());
                            ImAdd::ColorEditor("##name", (float*)&col_name, false);

                            ImAdd::CheckBox("weapon", &weapon);
                            ImGui::SameLine(ImGui::GetCursorPosX() + ImGui::CalcItemWidth() - ImAdd::GetColorEditorWidth());
                            ImAdd::ColorEditor("##weapon", (float*)&col_weapon, false);

                            ImAdd::CheckBox("weapon icon", &weapon_icon);
                            ImGui::SameLine(ImGui::GetCursorPosX() + ImGui::CalcItemWidth() - ImAdd::GetColorEditorWidth());
                            ImAdd::ColorEditor("##weapon icon", (float*)&col_weapon_icon, false);

                            ImAdd::CheckBox("ammo", &ammo);
                            ImGui::SameLine(ImGui::GetCursorPosX() + ImGui::CalcItemWidth() - ImAdd::GetColorEditorWidth());
                            ImAdd::ColorEditor("##ammo", (float*)&col_ammo, false);

                            ImAdd::CheckBox("health", &health);
                            ImAdd::CheckBox("flags", &flags);
                            ImAdd::ComboMultiSelect("##flags", &flags_value);
                            ImAdd::CheckBox("glow", &glow);
                            ImGui::SameLine(ImGui::GetCursorPosX() + ImGui::CalcItemWidth() - ImAdd::GetColorEditorWidth());
                            ImAdd::ColorEditor("##glow", (float*)&col_glow);
                            ImAdd::CheckBox("dormant", &dormant);
                            ImAdd::SliderInt("##dormant", &dormant_value, 0, 12, "%ds");
                        }
                        ImAdd::EndChild();
                        if (ImAdd::BeginChild("pickups", ImVec2(group_width, ImGui::GetFontSize() * 11.5f - style.CellPadding.y * 2.0f + ImGui::GetFrameHeight() + style.ItemInnerSpacing.y * 11.0f + style.ChildPadding.y * 2.0f)))
                        {
                            static bool dropped_weapons = true;
                            static ImVec4 col_dropped_weapons = ImVec4(1, 1, 1, 1);
                            static ImMultiComboItems dropped_weapon_types =
                            {
                                { "rifles", false },
                                { "snipers", false },
                                { "shotguns", false },
                                { "smgs", false },
                                { "heavy", false },
                                { "pistols", false },
                                { "equipment", false }
                            };
                            static bool dropped_weapons_ammo = false;
                            static bool grenades = true;
                            static bool grenades_prediction = true;
                            static bool bomb = true;
                            static bool radar = true;
                            static bool velocity_render = false;
                            static bool velocity_graph = false;
                            static bool recoil_crosshair = false;
                            static int viewmodel_fov = 15;

							ImAdd::CheckBox("dropped weapons", &dropped_weapons);
                            ImGui::SameLine(ImGui::GetCursorPosX() + ImGui::CalcItemWidth() - ImAdd::GetColorEditorWidth());
                            ImAdd::ColorEditor("##bounding box", (float*)&col_dropped_weapons, false);
							ImAdd::ComboMultiSelect("##dropped weapon types", &dropped_weapon_types);
                            ImAdd::CheckBox("dropped weapons ammo", &dropped_weapons_ammo);
                            ImAdd::CheckBox("grenades", &grenades);
                            ImAdd::CheckBox("grenades prediction", &grenades_prediction);
                            ImAdd::CheckBox("bomb", &bomb);
                            ImAdd::CheckBox("radar", &radar);
                            ImAdd::CheckBox("velocity render", &velocity_render);
                            ImAdd::CheckBox("velocity graph", &velocity_graph);
                            ImAdd::CheckBox("recoil crosshair", &recoil_crosshair);
							ImAdd::SliderInt("viewmodel fov", &viewmodel_fov, 0, 100, "%d%%");
                        }
                        ImAdd::EndChild();
                        ImGui::EndGroup();
                        ImGui::SameLine();
                        if (ImAdd::BeginChild("chams", ImVec2(0, 0)));
                        {
							static bool enable = true;
                            static int target = 0;

                            ImAdd::CheckBox("enable", &enable);
                            ImAdd::Combo("##target", &target, { "self", "team", "enemy", "pickups" });

                            if (target == 3)
                            {
								static bool visible = true;
                                static bool behindwall = true;
                                static bool specular = false;
                                static bool wireframe = true;

                                static ImVec4 col_visible = ImVec4(0, 1, 0, 1);
                                static ImVec4 col_behindwall = ImVec4(1, 0, 0, 1);
                                static ImVec4 col_specular = ImVec4(1, 1, 1, 1);

                                ImAdd::CheckBox("visible", &visible);
                                ImGui::SameLine(ImGui::GetCursorPosX() + ImGui::CalcItemWidth() - ImAdd::GetColorEditorWidth());
                                ImAdd::ColorEditor("##visible", (float*)&col_visible, false);

                                ImAdd::CheckBox("behindwall", &behindwall);
                                ImGui::SameLine(ImGui::GetCursorPosX() + ImGui::CalcItemWidth() - ImAdd::GetColorEditorWidth());
                                ImAdd::ColorEditor("##behindwall", (float*)&col_behindwall, false);

                                ImAdd::CheckBox("specular", &specular);
                                ImGui::SameLine(ImGui::GetCursorPosX() + ImGui::CalcItemWidth() - ImAdd::GetColorEditorWidth());
                                ImAdd::ColorEditor("##specular", (float*)&col_specular, false);

                                ImAdd::CheckBox("wireframe", &wireframe);
                            }
                            else
                            {
                            }
                        }
                        ImAdd::EndChild();
                    }
                    else if (selected_tab_index == 3)
                    {

                    }
                    else if (selected_tab_index == 4)
                    {
                        if (ImAdd::BeginChild("presets", ImVec2(group_width, 0.0f)))
                        {
							static std::vector<const char*> cfg_presets = { "default", "cfg1", "cfg2", "cfg3" };
							static int selected_cfg_preset = -1;

							ImAdd::ListBox("configs list", &selected_cfg_preset, cfg_presets, ImVec2(0, 200));

                            static char sz_new_cfg[21] = {};
                            ImAdd::InputText("input", sz_new_cfg, IM_ARRAYSIZE(sz_new_cfg));
                        }
                        ImAdd::EndChild();
                        ImGui::SameLine();
                        ImGui::BeginGroup();
                        if (ImAdd::BeginChild("menu", ImVec2(0.0f, group_height)))
                        {

                        }
                        ImAdd::EndChild();
                        if (ImAdd::BeginChild("theme", ImVec2(0.0f, 0.0f)))
                        {

                        }
                        ImAdd::EndChild();
                        ImGui::BeginGroup();
                    }
                    else if (selected_tab_index == 5)
                    {

                    }

                    ImGui::PopStyleVar();
                }
                ImAdd::EndChild();
            }
            ImGui::EndChild();
        }
        ImGui::EndChild();
    }
    ImGui::End();
}

void Menu::Shutdown()
{
    if (!m_bInitialized) return;

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    m_bInitialized = false;
}

void Menu::InvalidateDeviceObjects()
{
    if (!m_bInitialized) return;

    ImGui_ImplDX11_InvalidateDeviceObjects();
}

void Menu::CreateDeviceObjects()
{
    if (!m_bInitialized) return;

    ImGui_ImplDX11_CreateDeviceObjects();
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
bool Menu::HandleMessage(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    if (!m_bInitialized) return false;

#if 0
    if (uMsg == WM_KEYDOWN && wParam == VK_DELETE)
    {
        // Toggle menu

        return true; // important, incase we trying to close the menu while selecting an input, delete wont cause the content to be erased
    }
#endif

    return ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam);
}
