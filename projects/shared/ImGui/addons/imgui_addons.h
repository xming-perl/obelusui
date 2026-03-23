//============ Copyright KiwiHax, All rights reserved ============//
//
//  Purpose: 
//
//================================================================//

#pragma once

//#include <pair>
#include <vector>

#include "../imgui.h"
#include "../imgui_internal.h"

#define IMADD_ANIMATIONS_SPEED	0.07f
//#define IMADD_ENABLE_DEBUG_RENDER

typedef std::vector<std::pair<const char*, bool>> ImMultiComboItems;

namespace ImAdd
{
	// Helpers
	ImVec4  HexToColorVec4(unsigned int hex_color, float alpha = 1.0f);
	float   CalcKeyBindWidth(ImGuiKey key);
	float	GetColorEditorHeight();
	float	GetColorEditorWidth();

	// Tabs
	bool	Tab(const char* label, bool selected = false, const ImVec2& size_arg = ImVec2(0, 0));

	// Window stuff
	bool	CloseButton(const char* str_id, float size);

	// Widgets
	void    DoubleText(ImVec4 color1, ImVec4 color2, const char* label1, const char* label2);
	void    SeparatorText(const char* label, float thickness = 1.0f);
	void    VSeparator(float margin = 0.0f, float thickness = 1.0f);
	bool	Button(const char* label, const ImVec2& size_arg = ImVec2(0, 0), ImGuiButtonFlags button_flags = 0, ImDrawFlags draw_flags = 0);
	bool	ButtonAccent(const char* label, const ImVec2& size_arg = ImVec2(0, 0), ImGuiButtonFlags button_flags = 0, ImDrawFlags draw_flags = 0);
	bool    CheckBox(const char* label, bool* v);

	// Sliders
	bool	SliderScalar(const char* label, ImGuiDataType data_type, void* p_data, const void* p_min, const void* p_max, const char* format = NULL);
	bool	SliderFloat(const char* label, float* v, float v_min, float v_max, const char* format = "%.1f");
	bool	SliderInt(const char* label, int* v, int v_min, int v_max, const char* format = "%d");

	// Combo
	bool	ComboItem(const char* label, bool selected = false, const ImVec2& size_arg = ImVec2(0, 0));
	bool	BeginCombo(const char* label, const char* preview_value);
	void	EndCombo(); // only call EndCombo() if BeginCombo() returns true!
//	bool	Combo(const char* label, int* current_item, const char* const items[], int items_count, int popup_max_height_in_items = -1);
//	bool	Combo(const char* label, int* current_item, const char* items_separated_by_zeros, int popup_max_height_in_items = -1);
	bool	Combo(const char* label, int* current_item, const char* (*getter)(void* user_data, int idx), void* user_data, int items_count, int popup_max_height_in_items = -1);
	bool	Combo(const char* label, int* current_item, const std::vector<const char*>& items, int height_in_items = -1);
	bool	ComboMultiSelect(const char* label, ImMultiComboItems* items, int height_in_items = -1);

	// List
	void	ListBox(const char* label, int* current_item, const std::vector<const char*>& items, const ImVec2 size_arg = ImVec2(0, 0));

	// Combo exposed internals
	bool	BeginComboPopup(ImGuiID popup_id, const ImRect& bb);

	// Color stuff
	bool	ColorButton(const char* desc_id, const ImVec4& col, const ImVec2& size_arg = ImVec2(0, 0), bool has_alpha = true);
	bool    ColorPicker(const char* label, float col[4], bool has_alpha = true, const float* ref_col = NULL);
	bool	ColorEditor(const char* label, float col[4], bool enable_alpha = true);

	// Custom Child
	void	ScrollBar(const char* str_id, ImGuiWindow* window, const ImVec2& size_arg = ImVec2(0, 0));
	bool	BeginChild(const char* str_id, const ImVec2& size_arg = ImVec2(0.0f, 0.0f), bool child_style = true);
	void	EndChild();

	// Keybind
	bool	KeyBind(const char* label, ImGuiKey* k);

	// Inputs
	bool	InputText(const char* placeholder, char* buf, size_t buf_size, ImGuiInputTextFlags flags = 0, ImGuiInputTextCallback callback = NULL, void* user_data = NULL);

	// Custom render
	void	RenderArrow(ImDrawList* draw_list, ImVec2 pos, ImU32 col, float sz, ImGuiDir direction);
	void	RenderCheckMark(ImDrawList* draw_list, ImVec2 pos, ImU32 col, float sz);
	void	RenderText(ImVec2 pos, const char* text, const char* text_end = NULL, bool hide_text_after_hash = true, bool has_outlines = false);
	void	RenderFrame(ImVec2 p_min, ImVec2 p_max, ImU32 fill_col, bool borders = true, bool shadows = false, bool inverted = false, float rounding = 0.0f, ImDrawFlags draw_flags = 0);
	void	RenderFrameBorder(ImVec2 p_min, ImVec2 p_max, bool shadow = false, bool inverted = false, float rounding = 0.0f, ImDrawFlags draw_flags = 0);

	// Debug
	void	RenderDebugFrame(const ImRect& bb);
	void	RenderNavCursor(const ImRect& bb, ImGuiID id, ImGuiNavRenderCursorFlags flags = ImGuiNavRenderCursorFlags_None); // Navigation highlight + debug rendering
}
