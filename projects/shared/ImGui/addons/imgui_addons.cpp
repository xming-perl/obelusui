//============ Copyright KiwiHax, All rights reserved ============//
//
//  Purpose: 
//
//================================================================//

#include "../imgui_internal.h"
#include "imgui_addons.h"

#include <map>
#include <unordered_map>
#include <string>

using namespace ImGui;

ImVec4 ImAdd::HexToColorVec4(unsigned int hex_color, float alpha)
{
    ImVec4 color;

    color.x = ((hex_color >> 16) & 0xFF) / 255.0f;
    color.y = ((hex_color >> 8) & 0xFF) / 255.0f;
    color.z = (hex_color & 0xFF) / 255.0f;
    color.w = alpha;

    return color;
}

float ImAdd::GetColorEditorWidth()
{
    ImGuiContext& g = *GImGui;

    return GetColorEditorHeight() * 2.0f;
}

float ImAdd::GetColorEditorHeight()
{
    ImGuiContext& g = *GImGui;

    return (g.FontSize - g.Style.CellPadding.y * 2.0f);
}

float ImAdd::CalcKeyBindWidth(ImGuiKey key)
{
    const char* ellipsis = "...";
    const float ellipsis_width = CalcTextSize(ellipsis).x;
    const float key_width = CalcTextSize(GetKeyName(key)).x;

    float w = CalcTextSize("[]").x;

    w += (ellipsis_width > key_width) ? ellipsis_width : key_width;

    return w;
}

bool ImAdd::Tab(const char* label, bool selected, const ImVec2& size_arg)
{
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems)
        return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);
    const ImVec2 label_size = CalcTextSize(label, NULL, true);

    ImVec2 pos = window->DC.CursorPos;
    ImVec2 size = CalcItemSize(size_arg, label_size.x + style.FramePadding.x * 2.0f, label_size.y + style.FramePadding.y * 2.0f);

    const ImRect bb(pos, pos + size);

    ItemSize(size);
    if (!ItemAdd(bb, id))
        return false;

    // Behaviors
    bool hovered, held;
    bool pressed = ButtonBehavior(bb, id, &hovered, &held);

    // Colors
    ImVec4 colFrame = GetStyleColorVec4((held && hovered && !selected) ? ImGuiCol_TabActive : (hovered && !selected) ? ImGuiCol_TabHovered : ImGuiCol_Tab);
    ImVec4 colLabel = GetStyleColorVec4(selected ? ImGuiCol_Header : hovered ? ImGuiCol_Text : ImGuiCol_TextDisabled);

    // Animations
    struct stColors_State {
        ImColor Frame;
        ImColor Label;
    };

    static std::map<ImGuiID, stColors_State> anim;
    auto it_anim = anim.find(id);

    if (it_anim == anim.end())
    {
        anim.insert({ id, stColors_State() });
        it_anim = anim.find(id);

        it_anim->second.Frame = colFrame;
        it_anim->second.Label = colLabel;
    }

    it_anim->second.Frame.Value = ImLerp(it_anim->second.Frame.Value, colFrame, 1.0f / IMADD_ANIMATIONS_SPEED * GetIO().DeltaTime);
    it_anim->second.Label.Value = ImLerp(it_anim->second.Label.Value, colLabel, 1.0f / IMADD_ANIMATIONS_SPEED * GetIO().DeltaTime);

    RenderFrame(bb.Min, bb.Max, it_anim->second.Frame, false, false, false, style.FrameRounding);
    window->DrawList->AddRectFilledMultiColorRounded(
        bb.Min, bb.Max,
        GetColorU32(ImGuiCol_FrameBgShadow, 0.0f), GetColorU32(ImGuiCol_FrameBgShadow, 0.0f),
        GetColorU32(ImGuiCol_FrameBgShadow, selected ? 0.7f : 1.0f), GetColorU32(ImGuiCol_FrameBgShadow, selected ? 0.7f : 1.0f),
        style.FrameRounding
    );
    RenderFrameBorder(bb.Min, bb.Max, false, false, style.FrameRounding);

    PushStyleColor(ImGuiCol_Text, it_anim->second.Label.Value);
    RenderTextClipped(bb.Min + style.FramePadding, bb.Max - style.FramePadding, label, NULL, &label_size, style.ButtonTextAlign, &bb);
    PopStyleColor();

    RenderNavCursor(bb, id);
    
    return pressed;
}

bool ImAdd::CloseButton(const char* str_id, float size_arg)
{
    if (size_arg <= 0.0f) return false;

    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems)
        return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(str_id);

    ImVec2 pos = window->DC.CursorPos;
    ImVec2 size = ImVec2(size_arg, size_arg);

    const ImRect bb(pos, pos + size);
    ItemSize(size);
    if (!ItemAdd(bb, id))
        return false;

    bool hovered, held;
    bool pressed = ButtonBehavior(bb, id, &hovered, &held);
    bool was_disabled = (g.CurrentItemFlags & ImGuiItemFlags_Disabled) != 0;

    // Colors
    ImVec4 colXMark = GetStyleColorVec4((held || was_disabled) ? ImGuiCol_TextDisabled : ImGuiCol_Text);

    // Animation
    struct stColors_State {
        ImColor XMark;
    };

    static std::map<ImGuiID, stColors_State> anim;
    auto it_anim = anim.find(id);

    if (it_anim == anim.end())
    {
        anim.insert({ id, stColors_State() });
        it_anim = anim.find(id);

        it_anim->second.XMark = colXMark;
    }

    it_anim->second.XMark.Value = ImLerp(it_anim->second.XMark.Value, colXMark, 1.0f / IMADD_ANIMATIONS_SPEED * ImGui::GetIO().DeltaTime);

    // Render
    ImVec2 center = bb.GetCenter();
    float cross_extent = size_arg * 0.5f * 0.7071f;
    center -= ImVec2(0.5f, 0.5f);
    window->DrawList->AddLine(center + ImVec2(+cross_extent, +cross_extent), center + ImVec2(-cross_extent, -cross_extent), it_anim->second.XMark, 1.5f);
    window->DrawList->AddLine(center + ImVec2(+cross_extent, -cross_extent), center + ImVec2(-cross_extent, +cross_extent), it_anim->second.XMark, 1.5f);

    RenderNavCursor(bb, id);

    return pressed;
}

void ImAdd::DoubleText(ImVec4 color1, ImVec4 color2, const char* label1, const char* label2)
{
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems)
        return;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(std::string(label1 + std::string(label2)).c_str());
    const ImVec2 label1_size = CalcTextSize(label1, NULL, true);
    const ImVec2 label2_size = CalcTextSize(label2, NULL, true);

    ImVec2 pos = window->DC.CursorPos;
    ImVec2 size = CalcItemSize(ImVec2(-0.1f, g.FontSize), label1_size.x + label2_size.x, g.FontSize);

    const ImRect total_bb(pos, pos + size);
    ItemSize(total_bb);
    if (!ItemAdd(total_bb, id)) {
        return;
    }

    PushStyleColor(ImGuiCol_Text, color1);
    RenderText(pos, label1);
    PopStyleColor();

    PushStyleColor(ImGuiCol_Text, color2);
    RenderText(pos + ImVec2(size.x - ImGui::CalcTextSize(label2).x, 0), label2);
    PopStyleColor();
}

void ImAdd::SeparatorText(const char* label, float thickness)
{
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems)
        return;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);
    const ImVec2 label_size = CalcTextSize(label, NULL, true);

    ImVec2 pos = window->DC.CursorPos;
    ImVec2 size = ImVec2(GetContentRegionAvail().x, g.FontSize);

    const ImRect total_bb(pos, pos + size);
    ItemSize(total_bb);
    if (!ItemAdd(total_bb, id)) {
        return;
    }

    window->DrawList->AddText(pos, GetColorU32(ImGuiCol_TextDisabled), label);

    if (thickness > 0)
        window->DrawList->AddLine(pos + ImVec2(label_size.x + style.ItemInnerSpacing.x, size.y / 2), pos + ImVec2(size.x, size.y / 2), GetColorU32(ImGuiCol_Separator), thickness);
}

void ImAdd::VSeparator(float margin, float thickness)
{
    if (thickness <= 0)
        return;

    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems)
        return;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;

    ImVec2 pos = window->DC.CursorPos;
    ImVec2 size = ImVec2(thickness, GetContentRegionAvail().y);

    const ImRect bb(pos, pos + size);
    const ImRect bb_rect(pos + ImVec2(0, margin), pos + size - ImVec2(0, margin));

    ItemSize(ImVec2(thickness, 0.0f));
    if (!ItemAdd(bb, 0))
        return;

    window->DrawList->AddRectFilled(bb_rect.Min, bb_rect.Max, GetColorU32(ImGuiCol_Separator));
}

bool ImAdd::Button(const char* label, const ImVec2& size_arg, ImGuiButtonFlags button_flags, ImDrawFlags draw_flags)
{
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems)
        return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);
    const ImVec2 label_size = CalcTextSize(label, NULL, true);

    ImVec2 pos = window->DC.CursorPos;
    ImVec2 size = CalcItemSize(size_arg, label_size.x + style.FramePadding.x * 2.0f, label_size.y + style.FramePadding.y * 2.0f);

    const ImRect total_bb(pos, pos + size);
    ItemSize(size);
    if (!ItemAdd(total_bb, id))
        return false;

    // Behaviors
    bool hovered, held;
    bool pressed = ButtonBehavior(total_bb, id, &hovered, &held, button_flags);

    // Colors
    ImVec4 colFrame = GetStyleColorVec4((hovered && held) ? ImGuiCol_ButtonActive : hovered ? ImGuiCol_ButtonHovered : ImGuiCol_Button);

    // Animation
    struct stColors_State {
        ImColor Frame;
    };

    static std::map<ImGuiID, stColors_State> anim;
    auto it_anim = anim.find(id);

    if (it_anim == anim.end())
    {
        anim.insert({ id, stColors_State() });
        it_anim = anim.find(id);

        it_anim->second.Frame = colFrame;
    }

    it_anim->second.Frame.Value = ImLerp(it_anim->second.Frame.Value, colFrame, 1.0f / IMADD_ANIMATIONS_SPEED * ImGui::GetIO().DeltaTime);

    RenderFrame(total_bb.Min, total_bb.Max, it_anim->second.Frame, false, false, false, style.FrameRounding, draw_flags);
    window->DrawList->AddRectFilledMultiColorRounded(total_bb.Min, total_bb.Max, GetColorU32(ImGuiCol_ButtonShadow, 0.0f), GetColorU32(ImGuiCol_ButtonShadow, 0.0f), GetColorU32(ImGuiCol_ButtonShadow), GetColorU32(ImGuiCol_ButtonShadow), style.FrameRounding, draw_flags);
    RenderFrameBorder(total_bb.Min, total_bb.Max, false, true, style.FrameRounding, draw_flags);
    
    RenderTextClipped(total_bb.Min + style.FramePadding, total_bb.Max - style.FramePadding, label, NULL, &label_size, style.ButtonTextAlign, &total_bb);

    RenderNavCursor(total_bb, id);

    return pressed;
}

bool ImAdd::ButtonAccent(const char* label, const ImVec2& size_arg, ImGuiButtonFlags button_flags, ImDrawFlags draw_flags)
{
    ImGuiContext& g = *GImGui;

    PushStyleColor(ImGuiCol_Border, g.Style.Colors[ImGuiCol_HeaderHovered]);
    PushStyleColor(ImGuiCol_Button, g.Style.Colors[ImGuiCol_Header]);
    PushStyleColor(ImGuiCol_ButtonHovered, g.Style.Colors[ImGuiCol_HeaderHovered]);
    PushStyleColor(ImGuiCol_ButtonActive, g.Style.Colors[ImGuiCol_HeaderActive]);
	bool result = ImAdd::Button(label, size_arg, button_flags, draw_flags);
    PopStyleColor(4);

    return result;
}

bool ImAdd::CheckBox(const char* label, bool* v)
{
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems)
        return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);
    const ImVec2 label_size = CalcTextSize(label, NULL, true);

    const float square_sz = g.FontSize;

    const ImVec2 pos = window->DC.CursorPos;
    const ImRect total_bb(pos, pos + ImVec2(square_sz + (label_size.x > 0.0f ? style.ItemInnerSpacing.x + label_size.x : 0.0f), square_sz));

    ItemSize(total_bb);
    if (!ItemAdd(total_bb, id))
    {
        return false;
    }

    bool hovered, held, checked = false;
    bool pressed = ButtonBehavior(total_bb, id, &hovered, &held);

    if (v)
    {
        checked = *v;
        if (pressed) *v = !*v;
    }

    const ImRect check_bb(ImVec2(pos.x + style.CellPadding.y, pos.y + style.CellPadding.y), pos + ImVec2(square_sz - style.CellPadding.y, square_sz - style.CellPadding.y));

    // Colors
    ImVec4 colFrame = GetStyleColorVec4(checked ? ImGuiCol_Header : (held && hovered) ? ImGuiCol_FrameBgActive : hovered ? ImGuiCol_FrameBgHovered : ImGuiCol_FrameBg);

    ImVec4 colMarkMain = GetStyleColorVec4(ImGuiCol_CheckMark);
    ImVec4 colMarkNull = colMarkMain;
    colMarkNull.w = 0.0f;
	ImVec4 colMark = checked ? colMarkMain : colMarkNull;

    // Animation
    struct stColors_State {
        ImColor Frame;
    };

    static std::map<ImGuiID, stColors_State> anim;
    auto it_anim = anim.find(id);

    if (it_anim == anim.end())
    {
        anim.insert({ id, stColors_State() });
        it_anim = anim.find(id);

        it_anim->second.Frame = colFrame;
    }

    it_anim->second.Frame.Value = ImLerp(it_anim->second.Frame.Value, colFrame, 1.0f / IMADD_ANIMATIONS_SPEED * ImGui::GetIO().DeltaTime);

    RenderFrame(check_bb.Min, check_bb.Max, it_anim->second.Frame, false, false, false, style.FrameRounding);

    window->DrawList->AddRectFilledMultiColorRounded(
        check_bb.Min, check_bb.Max,
        GetColorU32(ImGuiCol_FrameBgShadow, 0.0f),
        GetColorU32(ImGuiCol_FrameBgShadow, 0.0f),
        GetColorU32(ImGuiCol_FrameBgShadow),
        GetColorU32(ImGuiCol_FrameBgShadow),
        style.FrameRounding
    );

    if (style.WindowBorderSize > 0.0f)
    {
        RenderFrameBorder(check_bb.Min, check_bb.Max, true, false, style.FrameRounding);
    }
    
    if (label_size.x > 0.0f)
    {
        const ImVec2 label_pos = ImVec2(check_bb.Max.x + style.CellPadding.y + style.ItemInnerSpacing.x, total_bb.Min.y);

        RenderText(label_pos, label);
    }

    RenderNavCursor(total_bb, id);
    
    return pressed;
}

bool ImAdd::SliderScalar(const char* label, ImGuiDataType data_type, void* p_data, const void* p_min, const void* p_max, const char* format)
{
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems)
        return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);

    const float width = CalcItemWidth();

    const ImVec2 label_size = CalcTextSize(label, NULL, true);
    const bool has_label = label_size.x > 0;
    const float frame_pos_y = has_label ? (g.FontSize + style.ItemInnerSpacing.y) : 0.0f;
    const float frame_height = g.FontSize - style.CellPadding.y * 2.0f;

    // claculate buffer
    char value_buf[64];
    const char* value_buf_end = value_buf + DataTypeFormatString(value_buf, IM_ARRAYSIZE(value_buf), data_type, p_data, format);
    const ImVec2 value_buf_size = CalcTextSize(value_buf, value_buf_end);
    const float buf_offset_y = (value_buf_size.x > 0.0f) ? ImTrunc(value_buf_size.y / 2) : 0.0f;

    const ImVec2 pos = window->DC.CursorPos;
    ImVec2 size = ImVec2(width, frame_height + frame_pos_y + buf_offset_y);

    const float child_offset_x = g.FontSize + style.ItemInnerSpacing.x;
    const ImRect total_bb(pos, pos + size);
    const ImRect frame_bb(pos + ImVec2(child_offset_x, frame_pos_y), pos + ImVec2(width - child_offset_x, frame_pos_y + frame_height));

    ItemSize(total_bb);
    if (!ItemAdd(total_bb, id, &frame_bb, 0))
        return false;

    if (format == NULL)
        format = DataTypeGetInfo(data_type)->PrintFmt;

    const bool hovered = ItemHoverable(frame_bb, id, g.LastItemData.ItemFlags);
    const bool clicked = hovered && IsMouseClicked(0, ImGuiInputFlags_None, id);
    const bool held = g.ActiveId == id;
    const bool make_active = (clicked || g.NavActivateId == id);

    if (make_active)
    {
        SetActiveID(id, window);
        SetFocusID(id, window);
        FocusWindow(window);
        g.ActiveIdUsingNavDirMask |= (1 << ImGuiDir_Left) | (1 << ImGuiDir_Right);
    }

    // Colors
    ImU32 colFrame = GetColorU32((hovered && held) ? ImGuiCol_FrameBgActive : hovered ? ImGuiCol_FrameBgHovered : ImGuiCol_FrameBg);
    ImU32 colLine = GetColorU32(held ? ImGuiCol_SliderGrabActive : ImGuiCol_SliderGrab);

    // Grab logic
    ImRect grab_bb;
    const bool value_changed = SliderBehavior(frame_bb, id, data_type, p_data, p_min, p_max, format, 0, &grab_bb);
    if (value_changed)
        MarkItemEdited(id);

    float relative_value = 0.0f;
    if (data_type == ImGuiDataType_Float)
    {
        float val = *(float*)p_data;
        float min_val = *(float*)p_min;
        float max_val = *(float*)p_max;
        relative_value = (val - min_val) / (max_val - min_val);
    }
    else if (data_type == ImGuiDataType_S32)
    {
        int val = *(int*)p_data;
        int min_val = *(int*)p_min;
        int max_val = *(int*)p_max;
        relative_value = (float)(val - min_val) / (float)(max_val - min_val);
    }

    relative_value = ImClamp(relative_value, 0.0f, 1.0f);

    // Draw frame

    const float pad = ImTrunc(frame_height / 3.0f);

    window->DrawList->AddRectFilled(frame_bb.Min, frame_bb.Max, colFrame, style.FrameRounding);

    ImVec2 fill_end = ImTrunc(ImVec2(frame_bb.Min.x + relative_value * frame_bb.GetWidth(), frame_bb.Max.y));

    ImRect slider_bb = ImRect(ImTrunc(frame_bb.Min), ImTrunc(fill_end));

    if (slider_bb.Max.x > slider_bb.Min.x + style.FrameRounding)
    {
        window->DrawList->AddRectFilled(slider_bb.Min, slider_bb.Max, colLine, style.FrameRounding);
    }

    window->DrawList->AddRectFilledMultiColorRounded(frame_bb.Min, frame_bb.Max, GetColorU32(ImGuiCol_FrameBgShadow, 0.0f), GetColorU32(ImGuiCol_FrameBgShadow, 0.0f), GetColorU32(ImGuiCol_FrameBgShadow), GetColorU32(ImGuiCol_FrameBgShadow), style.FrameRounding);

    if (style.FrameBorderSize > 0.0f)
    {
        RenderFrameBorder(frame_bb.Min, frame_bb.Max, true, false, style.FrameRounding);
    }

    if (has_label) {
        RenderText(ImVec2(frame_bb.Min.x, total_bb.Min.y), label);
    }

    float centered_x = slider_bb.Max.x - ImTrunc(value_buf_size.x * 0.5f); // or grab center if available
    float min_x = frame_bb.Min.x;
    float max_x = frame_bb.Max.x - value_buf_size.x;

    float final_x = ImClamp(centered_x, min_x, max_x);

    RenderText(ImVec2(final_x, frame_bb.Max.y - buf_offset_y), value_buf, value_buf_end, false, true);

    RenderNavCursor(total_bb, id);

    return value_changed;
}

bool ImAdd::SliderFloat(const char* label, float* v, float v_min, float v_max, const char* format)
{
    return ImAdd::SliderScalar(label, ImGuiDataType_Float, v, &v_min, &v_max, format);
}

bool ImAdd::SliderInt(const char* label, int* v, int v_min, int v_max, const char* format)
{
    return ImAdd::SliderScalar(label, ImGuiDataType_S32, v, &v_min, &v_max, format);
}

//-------------------------------------------------------------------------
// [SECTION] Widgets: ComboBox
//-------------------------------------------------------------------------
// - CalcMaxPopupHeightFromItemCount() [Internal]
// - BeginCombo()
// - BeginComboPopup() [Internal]
// - EndCombo()
// - Combo()
//-------------------------------------------------------------------------

static float CalcMaxPopupHeightFromItemCount(int items_count)
{
    ImGuiContext& g = *GImGui;
    if (items_count <= 0)
        return FLT_MAX;

    const float spacing = g.Style.FramePadding.y; // item padding
	const float padding = g.Style.FramePadding.y; // popup window padding

    return (g.FontSize + spacing) * items_count - spacing + (padding * 2);
}

bool ImAdd::ComboItem(const char* label, bool selected, const ImVec2& size_arg)
{
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems)
        return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);
    const ImVec2 label_size = CalcTextSize(label, NULL, true);

	if (label_size.x == 0.0f)
        return false;

    ImVec2 pos = window->DC.CursorPos;
    const ImVec2 size(CalcItemSize(size_arg, label_size.x, label_size.y));

    const ImRect total_bb(pos, pos + size);
    ItemSize(size);
    if (!ItemAdd(total_bb, id))
        return false;

    // Behaviors
    bool hovered, held;
    bool pressed = ButtonBehavior(total_bb, id, &hovered, &held);

    // Colors
    ImVec4 colLabel = GetStyleColorVec4(selected ? ImGuiCol_Header : hovered ? ImGuiCol_Text : ImGuiCol_TextDisabled);

    // Animations
    struct stColors_State {
        ImColor Label;
    };

    static std::map<ImGuiID, stColors_State> anim;
    auto it_anim = anim.find(id);

    if (it_anim == anim.end())
    {
        anim.insert({ id, stColors_State() });
        it_anim = anim.find(id);

        it_anim->second.Label = colLabel;
    }

    it_anim->second.Label.Value = ImLerp(it_anim->second.Label.Value, colLabel, 1.0f / IMADD_ANIMATIONS_SPEED * GetIO().DeltaTime);

    PushStyleColor(ImGuiCol_Text, it_anim->second.Label.Value);
    RenderText(pos, label);
    PopStyleColor();

    RenderNavCursor(total_bb, id);
    
    return pressed;
}

bool ImAdd::BeginCombo(const char* label, const char* preview_value)
{
    ImGuiContext& g = *GImGui;
    ImGuiWindow* window = GetCurrentWindow();

    ImGuiNextWindowDataFlags backup_next_window_data_flags = g.NextWindowData.HasFlags;
    g.NextWindowData.ClearFlags(); // We behave like Begin() and need to consume those values
    if (window->SkipItems)
        return false;

    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);

    const float arrow_size = GetFrameHeight();
    const ImVec2 label_size = CalcTextSize(label, NULL, true);
    const float preview_width = (preview_value != NULL) ? CalcTextSize(preview_value, NULL, true).x : 0.0f;
    const float w = CalcItemWidth();
    
    const float child_offset_x = g.FontSize + style.ItemInnerSpacing.x;
    const ImRect total_bb(window->DC.CursorPos + ImVec2(child_offset_x, 0.0f), window->DC.CursorPos + ImVec2(w - child_offset_x, label_size.y + style.FramePadding.y * 2.0f) + ImVec2(0.0f, label_size.x > 0.0f ? style.ItemInnerSpacing.y + label_size.y : 0.0f));
    const ImRect frame_bb(total_bb.Min + ImVec2(0.0f, label_size.x > 0.0f ? style.ItemInnerSpacing.y + label_size.y : 0.0f), total_bb.Max);
    
    ItemSize(total_bb, style.FramePadding.y);
    if (!ItemAdd(total_bb, id, &total_bb))
        return false;

    // Open on click
    bool hovered, held;
    bool pressed = ButtonBehavior(frame_bb, id, &hovered, &held);
    const ImGuiID popup_id = ImHashStr("##ComboPopup", 0, id);
    bool popup_open = IsPopupOpen(popup_id, ImGuiPopupFlags_None);
    if (pressed && !popup_open)
    {
        OpenPopupEx(popup_id, ImGuiPopupFlags_None);
        popup_open = true;
    }

    // Colors
    ImVec4 colFrame = GetStyleColorVec4(hovered ? ImGuiCol_ButtonHovered : ImGuiCol_Button);

    // Animation
    struct stColors_State {
        ImColor Frame;
    };

    static std::map<ImGuiID, stColors_State> anim;
    auto it_anim = anim.find(id);

    if (it_anim == anim.end())
    {
        anim.insert({ id, stColors_State() });
        it_anim = anim.find(id);

        it_anim->second.Frame = colFrame;
    }

    it_anim->second.Frame.Value = ImLerp(it_anim->second.Frame.Value, colFrame, 1.0f / IMADD_ANIMATIONS_SPEED * ImGui::GetIO().DeltaTime);

    // Render shape
    const float value_x2 = ImMax(frame_bb.Min.x, frame_bb.Max.x - arrow_size);

    RenderFrame(frame_bb.Min, frame_bb.Max, it_anim->second.Frame, false, false, false, style.FrameRounding);
    window->DrawList->AddRectFilledMultiColorRounded(frame_bb.Min, frame_bb.Max, GetColorU32(ImGuiCol_ButtonShadow, 0.0f), GetColorU32(ImGuiCol_ButtonShadow, 0.0f), GetColorU32(ImGuiCol_ButtonShadow), GetColorU32(ImGuiCol_ButtonShadow), style.FrameRounding);

    if (value_x2 + arrow_size - style.FramePadding.x <= frame_bb.Max.x)
    {
        RenderArrow(window->DrawList, ImVec2(value_x2 + ImTrunc(style.FramePadding.y), frame_bb.Min.y + ImTrunc(style.FramePadding.y)), GetColorU32(ImGuiCol_TextDisabled), g.FontSize, ImGuiDir_Down);
    }

    RenderFrameBorder(frame_bb.Min, frame_bb.Max, false, true, style.FrameRounding);

    // Render preview and label
    if (preview_value != NULL)
    {
        RenderTextClipped(frame_bb.Min + style.FramePadding, ImVec2(value_x2, frame_bb.Max.y), preview_value, NULL, NULL);
    }

    if (label_size.x > 0)
        RenderText(total_bb.Min, label);

    RenderNavCursor(frame_bb, id);
    
    if (!popup_open)
        return false;

	// Restore previous NextWindowData flags
    g.NextWindowData.HasFlags = backup_next_window_data_flags;

    return BeginComboPopup(popup_id, frame_bb);
}

bool ImAdd::BeginComboPopup(ImGuiID popup_id, const ImRect& bb)
{
    ImGuiContext& g = *GImGui;

    if (!IsPopupOpen(popup_id, ImGuiPopupFlags_None))
    {
        g.NextWindowData.ClearFlags();
        return false;
    }

    // Set popup size
    float w = bb.GetWidth();
    if (g.NextWindowData.HasFlags & ImGuiNextWindowDataFlags_HasSizeConstraint)
    {
        g.NextWindowData.SizeConstraintRect.Min.x = ImMax(g.NextWindowData.SizeConstraintRect.Min.x, w);
    }
    else
    {
        int popup_max_height_in_items = 8;

        ImVec2 constraint_min(0.0f, 0.0f), constraint_max(FLT_MAX, FLT_MAX); 
        constraint_min.x = w;
        constraint_max.y = CalcMaxPopupHeightFromItemCount(popup_max_height_in_items);

        SetNextWindowSizeConstraints(constraint_min, constraint_max);
    }

    // This is essentially a specialized version of BeginPopupEx()
    char popup_name[16];
    ImFormatString(popup_name, IM_ARRAYSIZE(popup_name), "##Combo_%02d", g.BeginComboDepth); // Recycle windows based on depth
    char scrollbar_name[16];
    ImFormatString(scrollbar_name, IM_ARRAYSIZE(scrollbar_name), "##Scrol_%02d", g.BeginComboDepth); // Recycle windows based on depth

    // Set position given a custom constraint (peak into expected window size so we can position it)
    // FIXME: This might be easier to express with an hypothetical SetNextWindowPosConstraints() function?
    // FIXME: This might be moved to Begin() or at least around the same spot where Tooltips and other Popups are calling FindBestWindowPosForPopupEx()?
    if (ImGuiWindow* popup_window = FindWindowByName(popup_name))
    {
        if (popup_window->WasActive)
        {
            // Always override 'AutoPosLastDirection' to not leave a chance for a past value to affect us.
            ImVec2 size_expected = CalcWindowNextAutoFitSize(popup_window);
            
            popup_window->AutoPosLastDirection = ImGuiDir_Down;
            ImRect r_outer = GetPopupAllowedExtentRect(popup_window);
            ImRect r_frame = ImRect(ImVec2(bb.Min.x, bb.Min.y - g.Style.FramePadding.y), ImVec2(bb.Max.x, bb.Max.y + g.Style.FramePadding.y));
            ImVec2 pos = FindBestWindowPosForPopupEx(bb.GetBL() + ImVec2(0.0f, g.Style.FramePadding.y), size_expected, &popup_window->AutoPosLastDirection, r_outer, r_frame, ImGuiPopupPositionPolicy_ComboBox);
            
            SetNextWindowPos(pos);
        }
    }

    // We don't use BeginPopupEx() solely because we have a custom name string, which we could make an argument to BeginPopupEx()
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_Popup | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoBackground;
    PushStyleVar(ImGuiStyleVar_WindowPadding, g.Style.FramePadding); // Horizontally align ourselves with the framed text
    PushStyleVar(ImGuiStyleVar_PopupBorderSize, 0.0f); // Remove window border's clip issue when drawing a custom background
    bool ret = Begin(popup_name, NULL, window_flags);
    PopStyleVar();
    if (!ret)
    {
        EndPopup();
        if (!g.IO.ConfigDebugBeginReturnValueOnce && !g.IO.ConfigDebugBeginReturnValueLoop) // Begin may only return false with those debug tools activated.
            IM_ASSERT(0); // This should never happen as we tested for IsPopupOpen() above
        
        return false;
    }

    // Custom scrollbar logics
	ImGuiWindow* popup_window = g.CurrentWindow;
    const ImVec2 cur_pos = popup_window->DC.CursorPos;
    const ImVec2 pos = popup_window->Pos;
    const ImVec2 size = popup_window->Size;
    bool has_scroll = popup_window->DC.NavWindowHasScrollY;

    RenderFrame(pos, pos + size, GetColorU32(ImGuiCol_Button), true, true, false, g.Style.FrameRounding);

    if (has_scroll)
    {
        SetCursorScreenPos(pos + ImVec2(size.x - g.Style.ScrollbarSize - g.Style.WindowPadding.x, g.Style.WindowPadding.y));
        ImAdd::ScrollBar(scrollbar_name, popup_window, ImVec2(g.Style.ScrollbarSize, size.y - g.Style.WindowPadding.y * 2.0f));
    }

    SetCursorScreenPos(cur_pos);

    if (has_scroll)
    {
        popup_window->ContentRegionRect.Max.x -= g.Style.ScrollbarSize + g.Style.WindowPadding.x;
    }

    PopStyleVar();

    g.BeginComboDepth++;

    return true;
}

void ImAdd::EndCombo()
{
    ImGuiContext& g = *GImGui;
    EndPopup();
    g.BeginComboDepth--;
}

/*
// Getter for the old Combo() API: const char*[]
static const char* Items_ArrayGetter(void* data, int idx)
{
    const char* const* items = (const char* const*)data;
    return items[idx];
}

// Getter for the old Combo() API: "item1\0item2\0item3\0"
static const char* Items_SingleStringGetter(void* data, int idx)
{
    const char* items_separated_by_zeros = (const char*)data;
    int items_count = 0;
    const char* p = items_separated_by_zeros;
    while (*p)
    {
        if (idx == items_count)
            break;
        p += ImStrlen(p) + 1;
        items_count++;
    }
    return *p ? p : NULL;
}
*/

// Getter for the new Combo() API: { "item1", "item3", "item3" }
static const char* Items_StdVectorGetter(void* data, int idx)
{
    auto& items = *static_cast<const std::vector<const char*>*>(data);
    return (idx >= 0 && idx < (int)items.size()) ? items[idx] : nullptr;
}

// Old API, prefer using BeginCombo() nowadays if you can.
bool ImAdd::Combo(const char* label, int* current_item, const char* (*getter)(void* user_data, int idx), void* user_data, int items_count, int popup_max_height_in_items)
{
    ImGuiContext& g = *GImGui;

    // Call the getter to obtain the preview string which is a parameter to BeginCombo()
    const char* preview_value = NULL;
    if (*current_item >= 0 && *current_item < items_count)
        preview_value = getter(user_data, *current_item);

    // The old Combo() API exposed "popup_max_height_in_items". The new more general BeginCombo() API doesn't have/need it, but we emulate it here.
    if (popup_max_height_in_items != -1 && !(g.NextWindowData.HasFlags & ImGuiNextWindowDataFlags_HasSizeConstraint))
        SetNextWindowSizeConstraints(ImVec2(0, 0), ImVec2(FLT_MAX, CalcMaxPopupHeightFromItemCount(popup_max_height_in_items)));

    if (!BeginCombo(label, preview_value))
        return false;

    PushStyleVar(ImGuiStyleVar_ItemSpacing, g.Style.FramePadding);

    ImGui::GetWindowDrawList()->PushClipRect(ImGui::GetWindowPos() + ImVec2(g.Style.FrameBorderSize, g.Style.FrameBorderSize) * 2.0f, ImGui::GetWindowPos() + ImGui::GetWindowSize() - ImVec2(g.Style.FrameBorderSize, g.Style.FrameBorderSize) * 2.0f, true);

    // Display items
    bool value_changed = false;
    ImGuiListClipper clipper;
    clipper.Begin(items_count);
    clipper.IncludeItemByIndex(*current_item);

    while (clipper.Step())
    {
        for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
        {
            const char* item_text = getter(user_data, i);
            if (item_text == NULL)
                item_text = "*Unknown item*";

            PushID(i);

            const bool item_selected = (i == *current_item);
            if (ComboItem(item_text, item_selected, ImVec2(GetContentRegionAvail().x, 0.0f)) && *current_item != i)
            {
                value_changed = true;
                *current_item = i;
                CloseCurrentPopup();
            }
            if (item_selected)
                SetItemDefaultFocus();

            PopID();
        }
    }

    ImGui::GetWindowDrawList()->PopClipRect();

    PopStyleVar();
    EndCombo();
    if (value_changed)
        MarkItemEdited(g.LastItemData.ID);

    return value_changed;
}

/*
// Combo box helper allowing to pass an array of strings.
bool ImAdd::Combo(const char* label, int* current_item, const char* const items[], int items_count, int height_in_items)
{
    const bool value_changed = Combo(label, current_item, Items_ArrayGetter, (void*)items, items_count, height_in_items);
    return value_changed;
}

// Combo box helper allowing to pass all items in a single string literal holding multiple zero-terminated items "item1\0item2\0"
bool ImAdd::Combo(const char* label, int* current_item, const char* items_separated_by_zeros, int height_in_items)
{
    int items_count = 0;
    const char* p = items_separated_by_zeros;       // FIXME-OPT: Avoid computing this, or at least only when combo is open
    while (*p)
    {
        p += ImStrlen(p) + 1;
        items_count++;
    }
    bool value_changed = Combo(label, current_item, Items_SingleStringGetter, (void*)items_separated_by_zeros, items_count, height_in_items);
    return value_changed;
}
*/

bool ImAdd::Combo(const char* label, int* current_item, const std::vector<const char*>& items, int height_in_items)
{
    return Combo(label, current_item, Items_StdVectorGetter, (void*)&items, (int)items.size(), height_in_items);
}

bool ImAdd::ComboMultiSelect(const char* label, ImMultiComboItems* _items, int height_in_items)
{
    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;

    auto& items = *_items;
    int items_count = items.size();

    // obtain the preview string which is a parameter to BeginCombo()
    std::string preview_value; // FIXME, dont use std::string

    for (int i = 0; i < items_count; ++i)
    {
        if (items[i].second)
            preview_value += ", " + std::string(items[i].first);
    }

    // remove the extra part
    preview_value = preview_value.empty() ? "none" : preview_value.substr(2);

    // Calculate best preview label
    const float child_offset_x = g.FontSize + style.ItemInnerSpacing.x;
    const float width = CalcItemWidth() - child_offset_x * 2.0f;
    const ImVec2 preview_size = CalcTextSize(preview_value.c_str(), nullptr, false);

    if (preview_size.x + style.FramePadding.x > (width - style.FramePadding.x * 3.0f + g.FontSize))
    {
        const float max_width = width - style.FramePadding.x * 3.0f - g.FontSize;

        const char* ellipsis = "...";
        const float ellipsis_width = CalcTextSize(ellipsis).x;

        std::string trimmed;
        trimmed.reserve(preview_value.size());

        for (char c : preview_value)
        {
            trimmed.push_back(c);

            if (CalcTextSize(trimmed.c_str()).x + ellipsis_width > max_width)
            {
                trimmed.pop_back();
                break;
            }
        }

        preview_value = trimmed + ellipsis;
    }

    // The old Combo() API exposed "popup_max_height_in_items". The new more general BeginCombo() API doesn't have/need it, but we emulate it here.
    if (height_in_items != -1 && !(g.NextWindowData.HasFlags & ImGuiNextWindowDataFlags_HasSizeConstraint))
        SetNextWindowSizeConstraints(ImVec2(0, 0), ImVec2(FLT_MAX, CalcMaxPopupHeightFromItemCount(height_in_items)));

    if (!BeginCombo(label, preview_value.c_str()))
        return false;

    PushStyleVar(ImGuiStyleVar_ItemSpacing, style.FramePadding);

    ImGui::GetWindowDrawList()->PushClipRect(ImGui::GetWindowPos() + ImVec2(g.Style.FrameBorderSize, g.Style.FrameBorderSize) * 2.0f, ImGui::GetWindowPos() + ImGui::GetWindowSize() - ImVec2(g.Style.FrameBorderSize, g.Style.FrameBorderSize) * 2.0f, true);
    
    int first_selected_index = -1;

    for (int i = 0; i < items_count; i++)
    {
        if (items[i].second)
        {
            first_selected_index = i;
            break;
        }
    }

    // Display items
    bool value_changed = false;
    ImGuiListClipper clipper;
    clipper.Begin(items_count);
    
    if (first_selected_index >= 0)
        clipper.IncludeItemByIndex(first_selected_index);

    while (clipper.Step())
    {
        for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
        {
            auto& current_item = items[i];

            const char* item_text = current_item.first;
            if (item_text == NULL)
                item_text = "*Unknown item*";

            PushID(i);

            const bool item_selected = current_item.second;
            if (ComboItem(item_text, item_selected, ImVec2(GetContentRegionAvail().x, 0.0f)))
            {
                value_changed = true;
                current_item.second = !current_item.second;
                //CloseCurrentPopup();
            }
           
            if (item_selected)
            {
                SetItemDefaultFocus();
            }

            PopID();
        }
    }


    ImGui::GetWindowDrawList()->PopClipRect();

    PopStyleVar();
    EndCombo();
    if (value_changed)
        MarkItemEdited(g.LastItemData.ID);

    return value_changed;
}

void ImAdd::ListBox(const char* label, int* current_item, const std::vector<const char*>& items, const ImVec2 size_arg)
{
    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;

    PushStyleColor(ImGuiCol_MenuBarBg, style.Colors[ImGuiCol_PopupBg]);
    BeginGroup();
    PushStyleVar(ImGuiStyleVar_ItemSpacing, style.ItemInnerSpacing);
    Text(label);
    PopStyleVar();
    PushStyleVar(ImGuiStyleVar_WindowPadding, style.FramePadding * 2.0f);
    if (BeginChild(label, size_arg, false))
    {
        for (int i = 0; i < items.size(); i++)
        {
            const bool selected = (i == *current_item);
            if (ComboItem(items[i], selected, ImVec2(GetContentRegionAvail().x, 0.0f)) && !selected)
            {
                *current_item = i;
                MarkItemEdited(GImGui->LastItemData.ID);
            }
		}
    }
    EndChild();
    PopStyleVar();
    EndGroup();
    PopStyleColor();
}

bool ImAdd::ColorButton(const char* desc_id, const ImVec4& col, const ImVec2& size_arg, bool has_alpha)
{
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems)
        return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(desc_id);

    ImVec2 pos = window->DC.CursorPos;
    const ImVec2 size(CalcItemSize(size_arg, GetColorEditorWidth(), GetColorEditorHeight() + style.CellPadding.y * 2.0f));
    const ImRect bb(pos, pos + size);
    const ImRect bb_frame(pos + ImVec2(0.0f, style.CellPadding.y), pos + size - ImVec2(0.0f, style.CellPadding.y));

    ItemSize(bb);
    if (!ItemAdd(bb, id))
        return false;

    bool hovered, held;
    bool pressed = ButtonBehavior(bb, id, &hovered, &held);

    ImVec4 col_rgb = col;
    ImVec4 col_rgb_without_alpha(col_rgb.x, col_rgb.y, col_rgb.z, 1.0f);

    ImVec4 col_source = has_alpha ? col_rgb : col_rgb_without_alpha;

    if (col_source.w < 1.0f && has_alpha)
        RenderColorRectWithAlphaCheckerboard(window->DrawList, bb_frame.Min, bb_frame.Max, GetColorU32(col_source), ImMin(size.x, size.y) / 2.0f, ImVec2(0, 0), style.FrameRounding);
    else
        window->DrawList->AddRectFilled(bb_frame.Min, bb_frame.Max, GetColorU32(col_source), style.FrameRounding);

    window->DrawList->AddRectFilledMultiColorRounded(bb_frame.Min, bb_frame.Max, GetColorU32(ImGuiCol_FrameBgShadow, 0.0f), GetColorU32(ImGuiCol_FrameBgShadow, 0.0f), GetColorU32(ImGuiCol_FrameBgShadow), GetColorU32(ImGuiCol_FrameBgShadow), style.FrameRounding);

    if (style.FrameBorderSize > 0)
	RenderFrameBorder(bb_frame.Min - ImVec2(style.FrameBorderSize, style.FrameBorderSize), bb_frame.Max + ImVec2(style.FrameBorderSize, style.FrameBorderSize), true, false, style.FrameRounding);

    RenderNavCursor(bb_frame, id);

    return pressed;
}

// Helper for ColorPicker()
static void RenderArrowsForVerticalBar(ImDrawList* draw_list, ImVec2 pos, ImVec2 half_sz, float bar_w, float alpha)
{
    ImU32 alpha8 = IM_F32_TO_INT8_SAT(alpha);
    ImGui::RenderArrowPointingAt(draw_list, ImVec2(pos.x + half_sz.x + 1, pos.y), ImVec2(half_sz.x + 2, half_sz.y + 1), ImGuiDir_Right, IM_COL32(0, 0, 0, alpha8));
    ImGui::RenderArrowPointingAt(draw_list, ImVec2(pos.x + half_sz.x, pos.y), half_sz, ImGuiDir_Right, IM_COL32(255, 255, 255, alpha8));
    ImGui::RenderArrowPointingAt(draw_list, ImVec2(pos.x + bar_w - half_sz.x - 1, pos.y), ImVec2(half_sz.x + 2, half_sz.y + 1), ImGuiDir_Left, IM_COL32(0, 0, 0, alpha8));
    ImGui::RenderArrowPointingAt(draw_list, ImVec2(pos.x + bar_w - half_sz.x, pos.y), half_sz, ImGuiDir_Left, IM_COL32(255, 255, 255, alpha8));
}

static void RenderArrowsForHorizontalBar(ImDrawList* draw_list, ImVec2 pos, ImVec2 half_sz, float bar_w, float alpha)
{
    ImU32 alpha8 = IM_F32_TO_INT8_SAT(alpha);
    ImGui::RenderArrowPointingAt(draw_list, ImVec2(pos.x, pos.y + half_sz.y + 1), ImVec2(half_sz.x + 1, half_sz.y + 2), ImGuiDir_Down, IM_COL32(0, 0, 0, alpha8));
    ImGui::RenderArrowPointingAt(draw_list, ImVec2(pos.x, pos.y + half_sz.y), half_sz, ImGuiDir_Down, IM_COL32(255, 255, 255, alpha8));
    ImGui::RenderArrowPointingAt(draw_list, ImVec2(pos.x, pos.y + bar_w - half_sz.y - 1), ImVec2(half_sz.x + 1, half_sz.y + 2), ImGuiDir_Up, IM_COL32(0, 0, 0, alpha8));
    ImGui::RenderArrowPointingAt(draw_list, ImVec2(pos.x, pos.y + bar_w - half_sz.y), half_sz, ImGuiDir_Up, IM_COL32(255, 255, 255, alpha8));
}

static void ColorEditRestoreH(const float* col, float* H)
{
    ImGuiContext& g = *GImGui;
    IM_ASSERT(g.ColorEditCurrentID != 0);
    if (g.ColorEditSavedID != g.ColorEditCurrentID || g.ColorEditSavedColor != ImGui::ColorConvertFloat4ToU32(ImVec4(col[0], col[1], col[2], 0)))
        return;
    *H = g.ColorEditSavedHue;
}

// ColorEdit supports RGB and HSV inputs. In case of RGB input resulting color may have undefined hue and/or saturation.
// Since widget displays both RGB and HSV values we must preserve hue and saturation to prevent these values resetting.
static void ColorEditRestoreHS(const float* col, float* H, float* S, float* V)
{
    ImGuiContext& g = *GImGui;
    IM_ASSERT(g.ColorEditCurrentID != 0);
    if (g.ColorEditSavedID != g.ColorEditCurrentID || g.ColorEditSavedColor != ImGui::ColorConvertFloat4ToU32(ImVec4(col[0], col[1], col[2], 0)))
        return;

    // When S == 0, H is undefined.
    // When H == 1 it wraps around to 0.
    if (*S == 0.0f || (*H == 0.0f && g.ColorEditSavedHue == 1))
        *H = g.ColorEditSavedHue;

    // When V == 0, S is undefined.
    if (*V == 0.0f)
        *S = g.ColorEditSavedSat;
}

bool ImAdd::ColorPicker(const char* label, float col[4], bool has_alpha, const float* ref_col)
{
    ImGuiContext& g = *GImGui;
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems)
        return false;

    ImDrawList* draw_list = window->DrawList;
    ImGuiStyle& style = g.Style;
    ImGuiIO& io = g.IO;

    const float rounding = style.FrameRounding;
    const bool is_readonly = ((g.NextItemData.ItemFlags | g.CurrentItemFlags) & ImGuiItemFlags_ReadOnly) != 0;
    g.NextItemData.ClearFlags();

    PushID(label);
    const bool set_current_color_edit_id = (g.ColorEditCurrentID == 0);
    if (set_current_color_edit_id)
        g.ColorEditCurrentID = window->IDStack.back();
    BeginGroup();

    // Setup
    ImVec2 picker_pos = window->DC.CursorPos;
    int components = has_alpha ? 4 : 3;
    float bars_size = GetFrameHeight();

    // Saturation/Value picking box
    float sv_picker_width = CalcItemWidth();
    float sv_picker_height = ImTrunc(sv_picker_width / 1.75f); // Saturation/Value picking box

    bars_size = g.FontSize + style.CellPadding.y * 2.0f;
    sv_picker_width = ImTrunc(sv_picker_width / bars_size) * bars_size;

    // Hue bar
    float bar_hue_pos_x = picker_pos.x;
    float bar_hue_pos_y = picker_pos.y + sv_picker_height + style.ItemInnerSpacing.y;

    // Alpha bar
    float bar_alpha_pos_x = picker_pos.x;
    float bar_alpha_pos_y = bar_hue_pos_y + bars_size + style.ItemInnerSpacing.y;

    float bars_triangles_half_sz = IM_TRUNC(bars_size * 0.20f);

    float backup_initial_col[4];
    memcpy(backup_initial_col, col, components * sizeof(float));

    float H = col[0], S = col[1], V = col[2];
    float R = col[0], G = col[1], B = col[2];

    // Hue is lost when converting from grayscale rgb (saturation=0). Restore it.
    ColorConvertRGBtoHSV(R, G, B, H, S, V);
    ColorEditRestoreHS(col, &H, &S, &V);

    bool value_changed = false, value_changed_h = false, value_changed_sv = false;

    PushItemFlag(ImGuiItemFlags_NoNav, true);

    // SV rectangle logic
    InvisibleButton("sv", ImVec2(sv_picker_width, sv_picker_height));
    if (IsItemActive() && !is_readonly)
    {
        S = ImSaturate((io.MousePos.x - picker_pos.x) / (sv_picker_width - 1));
        V = 1.0f - ImSaturate((io.MousePos.y - picker_pos.y) / (sv_picker_height - 1));
        ColorEditRestoreH(col, &H); // Greatly reduces hue jitter and reset to 0 when hue == 255 and color is rapidly modified using SV square.
        value_changed = value_changed_sv = true;
    }

    // Hue bar logic
    SetCursorScreenPos(ImVec2(bar_hue_pos_x, bar_hue_pos_y));
    InvisibleButton("hue", ImVec2(sv_picker_width, bars_size));
    if (IsItemActive() && !is_readonly)
    {
        H = ImSaturate((io.MousePos.x - bar_hue_pos_x) / (sv_picker_width - 1));
        value_changed = value_changed_h = true;
    }

    // Alpha bar logic
    ImRect bar1_bb(bar_alpha_pos_x, bar_alpha_pos_y, bar_alpha_pos_x + sv_picker_width, bar_alpha_pos_y + bars_size);
    if (has_alpha)
    {
        SetCursorScreenPos(bar1_bb.Min);
        InvisibleButton("alpha", bar1_bb.GetSize());
        //if (IsItemActive())
        if (IsItemActive() && !is_readonly)
        {
            col[3] = 1.0f - ImSaturate((io.MousePos.x - bar_alpha_pos_x) / (bar1_bb.GetWidth() - 1));
            value_changed = true;
        }
    }

    PopItemFlag(); // ImGuiItemFlags_NoNav

    // Convert back color to RGB
    if (value_changed_h || value_changed_sv)
    {
        ColorConvertHSVtoRGB(H, S, V, col[0], col[1], col[2]);
        g.ColorEditSavedHue = H;
        g.ColorEditSavedSat = S;
        g.ColorEditSavedID = g.ColorEditCurrentID;
        g.ColorEditSavedColor = ColorConvertFloat4ToU32(ImVec4(col[0], col[1], col[2], 0));
    }

    if (value_changed)
    {
        R = col[0];
        G = col[1];
        B = col[2];
        ColorConvertRGBtoHSV(R, G, B, H, S, V);
        ColorEditRestoreHS(col, &H, &S, &V);   // Fix local Hue as display below will use it immediately.
    }

    const int style_alpha8 = IM_F32_TO_INT8_SAT(style.Alpha);
    const ImU32 col_black = IM_COL32(0, 0, 0, style_alpha8);
    const ImU32 col_white = IM_COL32(255, 255, 255, style_alpha8);
    const ImU32 col_hues[6 + 1] = { IM_COL32(255,0,0,style_alpha8), IM_COL32(255,255,0,style_alpha8), IM_COL32(0,255,0,style_alpha8), IM_COL32(0,255,255,style_alpha8), IM_COL32(0,0,255,style_alpha8), IM_COL32(255,0,255,style_alpha8), IM_COL32(255,0,0,style_alpha8) };

    ImVec4 hue_color_f(1, 1, 1, style.Alpha); ColorConvertHSVtoRGB(H, 1, 1, hue_color_f.x, hue_color_f.y, hue_color_f.z);
    ImU32 hue_color32 = ColorConvertFloat4ToU32(hue_color_f);
    ImU32 user_col32_striped_of_alpha = ColorConvertFloat4ToU32(ImVec4(R, G, B, style.Alpha)); // Important: this is still including the main rendering/style alpha!!

    ImVec2 sv_cursor_pos;

    // Render SV Square
    draw_list->AddRectFilledMultiColorRounded(picker_pos, picker_pos + ImVec2(sv_picker_width, sv_picker_height), col_white, hue_color32, hue_color32, col_white, (rounding >= 1) ? rounding + 1.0f : rounding);
    draw_list->AddRectFilledMultiColorRounded(picker_pos, picker_pos + ImVec2(sv_picker_width, sv_picker_height), 0, 0, col_black, col_black, rounding);

    RenderFrameBorder(picker_pos, picker_pos + ImVec2(sv_picker_width, sv_picker_height), true, false, rounding);
#if 0
    ImVec4 border_color = style.Colors[ImGuiCol_Border];
    border_color.w = border_color.w == 0.0f ? 0.0f : 1.0f * style.Alpha;
    
    if (border_color.w > 0.0f)
    {
        PushStyleColor(ImGuiCol_Border, border_color);
        RenderFrameBorder(picker_pos, picker_pos + ImVec2(sv_picker_width, sv_picker_height), false, false, rounding);
        PopStyleColor();
    }
#endif

    sv_cursor_pos.x = ImClamp(IM_ROUND(picker_pos.x + ImSaturate(S) * sv_picker_width), picker_pos.x + 2, picker_pos.x + sv_picker_width - 2); // Sneakily prevent the circle to stick out too much
    sv_cursor_pos.y = ImClamp(IM_ROUND(picker_pos.y + ImSaturate(1 - V) * sv_picker_height), picker_pos.y + 2, picker_pos.y + sv_picker_height - 2);

    // Render Hue Bar
    for (int i = 0; i < 6; ++i)
    {
        ImDrawFlags draw_flags = i == 0 ? ImDrawFlags_RoundCornersLeft : i == 5 ? ImDrawFlags_RoundCornersRight : ImDrawFlags_RoundCornersNone;
        float w0 = ImTrunc(i * (sv_picker_width / 6));
        float w1 = ImTrunc((i + 1) * (sv_picker_width / 6));

        draw_list->AddRectFilledMultiColorRounded(
            ImVec2(bar_hue_pos_x + w0, bar_hue_pos_y),
            ImVec2(bar_hue_pos_x + w1, bar_hue_pos_y + bars_size),
            col_hues[i], col_hues[i + 1], col_hues[i + 1], col_hues[i], rounding, draw_flags);
    }

    float line_x = IM_ROUND(picker_pos.x + H * sv_picker_width);
    RenderFrameBorder(ImVec2(bar_hue_pos_x, bar_hue_pos_y), ImVec2(bar_hue_pos_x + sv_picker_width, bar_hue_pos_y + bars_size), true, false, rounding);
    RenderArrowsForHorizontalBar(draw_list, ImVec2(line_x, bar_hue_pos_y - 1), ImVec2(bars_triangles_half_sz, bars_triangles_half_sz + 1), bars_size + 2.0f, style.Alpha);

    // Render cursor/preview circle (clamp S/V within 0..1 range because floating points colors may lead HSV values to be out of range)
    float cursor_scale = ImMin(sv_picker_width, sv_picker_height) * 0.1f;
    float sv_cursor_rad = ImTrunc(value_changed_sv ? cursor_scale * 0.55f : cursor_scale * 0.40f);
    int sv_cursor_segments = draw_list->_CalcCircleAutoSegmentCount(sv_cursor_rad); // Lock segment count so the +1 one matches others.
    draw_list->AddCircleFilled(sv_cursor_pos, sv_cursor_rad, user_col32_striped_of_alpha, sv_cursor_segments);
    draw_list->AddCircle(sv_cursor_pos, sv_cursor_rad + 1, col_black, sv_cursor_segments);
    draw_list->AddCircle(sv_cursor_pos, sv_cursor_rad, col_white, sv_cursor_segments);

    // Render alpha bar
    if (has_alpha)
    {
        float alpha = ImSaturate(col[3]);
        RenderColorRectWithAlphaCheckerboard(draw_list, bar1_bb.Min, bar1_bb.Max, 0, bar1_bb.GetHeight() / 2.0f, ImVec2(0.0f, 0.0f), rounding);
        draw_list->AddRectFilledMultiColorRounded(bar1_bb.Min, bar1_bb.Max, user_col32_striped_of_alpha, user_col32_striped_of_alpha & ~IM_COL32_A_MASK, user_col32_striped_of_alpha & ~IM_COL32_A_MASK, user_col32_striped_of_alpha, rounding);
        float bar1_line_x = IM_ROUND(bar_alpha_pos_x + (1.0f - alpha) * sv_picker_width);
        RenderFrameBorder(bar1_bb.Min, bar1_bb.Max, true, false, rounding);
        RenderArrowsForHorizontalBar(draw_list, ImVec2(bar1_line_x, bar_alpha_pos_y - 1), ImVec2(bars_triangles_half_sz, bars_triangles_half_sz + 1), bars_size + 2.0f, style.Alpha);
    }

    EndGroup();

    if (value_changed && memcmp(backup_initial_col, col, components * sizeof(float)) == 0)
        value_changed = false;
    if (value_changed && g.LastItemData.ID != 0) // In case of ID collision, the second EndGroup() won't catch g.ActiveId
        MarkItemEdited(g.LastItemData.ID);

    if (set_current_color_edit_id)
        g.ColorEditCurrentID = 0;
    PopID();

    return value_changed;
}

bool ImAdd::ColorEditor(const char* label, float col[4], bool enable_alpha)
{
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems)
        return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImVec2 label_size = CalcTextSize(label, NULL, true);
    const float square_sz = g.FontSize + style.CellPadding.y * 2.0f;

    const ImVec4 col_v4(col[0], col[1], col[2], col[3]);

    BeginGroup();
    if (label_size.x > 0.0f)
    {
        Text(label);
        SameLine(GetContentRegionAvail().x - square_sz);
    }

    const ImVec2 curr_pos = window->DC.CursorPos;
    bool pressed = ColorButton(label, col_v4);
    EndGroup();

    if (pressed)
    {
        OpenPopup(label);
    }

    PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(style.FramePadding.x, style.FramePadding.x));
    PushStyleVar(ImGuiStyleVar_ItemSpacing, style.WindowPadding);
    PushStyleVar(ImGuiStyleVar_ItemInnerSpacing, style.WindowPadding);

    if (BeginPopup(label, ImGuiWindowFlags_NoMove))
    {
        SetWindowPos(curr_pos - style.WindowPadding, ImGuiCond_Always);

        PushItemWidth(170); // FIXME
        ColorPicker(label, col, enable_alpha);
        EndPopup();
    }

    PopStyleVar(3);
}

void ImAdd::ScrollBar(const char* str_id, ImGuiWindow* window, const ImVec2& size_arg)
{
    if (!window || window->SkipItems)
        return;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(str_id);

    ImVec2 pos = window->DC.CursorPos;
    ImVec2 size = CalcItemSize(size_arg, GetFrameHeight(), CalcItemWidth());
    const ImRect total_bb(pos, pos + size);
    ItemSize(size);
    if (!ItemAdd(total_bb, id))
        return;

    bool hovered, held;
    bool pressed = ButtonBehavior(total_bb, id, &hovered, &held);

    // Scroll metrics
    float visible_height = size.y;
    float total_height = window->ContentSize.y;
    float scroll_max = ImMax(window->ScrollMax.y, 0.0f);
    float scroll_y = window->Scroll.y;

    float scroll_height = (total_height > 0.0f)
        ? (visible_height / total_height) * visible_height
        : visible_height;

    scroll_height = ImClamp(scroll_height, 15.0f, visible_height);

    float scroll_top = (scroll_max > 0.0f)
        ? (scroll_y / scroll_max) * (visible_height - scroll_height)
        : 0.0f;

    // Handle drag-to-scroll
    if (held && scroll_max > 0.0f)
    {
        float mouse_delta = g.IO.MouseDelta.y;
        float scrollable_range = visible_height - scroll_height;
        if (scrollable_range > 0.0f)
        {
            float ratio = scroll_max / scrollable_range;
            window->Scroll.y = ImClamp(window->Scroll.y + mouse_delta * ratio, 0.0f, scroll_max);
        }
    }

    // Handle mouse wheel scrolling
    bool hovered_window = IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem);

    if (!held && (hovered || hovered_window) && scroll_max > 0.0f && !IsKeyDown(ImGuiKey_LeftShift))
    {
        // Disable native ImGui scrolling
        window->Flags |= ImGuiWindowFlags_NoScrollWithMouse;

        const float wheel_speed = 40.0f; // tweak to taste
        window->Scroll.y = ImClamp(
            window->Scroll.y - g.IO.MouseWheel * wheel_speed,
            0.0f,
            scroll_max
        );
    }

    // Colors
    ImU32 colGrab = GetColorU32(held ? ImGuiCol_ScrollbarGrabActive : hovered ? ImGuiCol_ScrollbarGrabHovered : ImGuiCol_ScrollbarGrab);

    // Draw background and grab
    window->DrawList->AddRectFilled(total_bb.Min, total_bb.Max, GetColorU32(ImGuiCol_ScrollbarBg), style.ScrollbarRounding);
    window->DrawList->AddRectFilled(
        ImVec2(total_bb.Min.x, total_bb.Min.y + scroll_top),
        ImVec2(total_bb.Max.x, total_bb.Min.y + scroll_top + scroll_height),
        colGrab,
        style.ScrollbarRounding
    );
    window->DrawList->AddRectFilledMultiColorRounded(
        ImVec2(total_bb.Min.x, total_bb.Min.y + scroll_top + ImTrunc(scroll_height / 2)),
        ImVec2(total_bb.Max.x, total_bb.Min.y + scroll_top + scroll_height),
        GetColorU32(ImGuiCol_FrameBgShadow, 0.0f),
        GetColorU32(ImGuiCol_FrameBgShadow, 0.0f),
        GetColorU32(ImGuiCol_FrameBgShadow),
        GetColorU32(ImGuiCol_FrameBgShadow),
        style.ScrollbarRounding
    );

    RenderFrameBorder(total_bb.Min, total_bb.Max, true, false, style.FrameRounding);

    RenderNavCursor(total_bb, id);
}

bool ImAdd::BeginChild(const char* label, const ImVec2& size_arg, bool child_style)
{
    ImGuiWindow* parent_window = GetCurrentWindow();
    if (parent_window->SkipItems)
        return false;

    const ImVec2 label_size = CalcTextSize(label, NULL, true);

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;

    const std::string str_id_scrollbar = std::string(label) + "##child##scrollbar";

    bool result = ImGui::BeginChild(label, size_arg, ImGuiChildFlags_None, ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollWithMouse);

    bool    has_label = child_style && label_size.x > 0.0f;
    float   label_offset_y = has_label ? 4.0f : 0.0f;
    float   label_padding_y = has_label ? (g.FontSize - label_offset_y) : 0.0f;

    if (result)
    {
        ImGuiWindow*    window  = GetCurrentWindow();
        ImVec2          cur_pos = window->DC.CursorPos;
        ImVec2          pos     = window->Pos;
        ImVec2          size    = window->Size;

        ImU32 bg_col = GetColorU32(child_style ? ImGuiCol_ChildBg : ImGuiCol_MenuBarBg);

        window->DrawList->AddRectFilled(pos, pos + size, bg_col);
		if (style.ChildBorderSize > 0.0f)
        {
            window->DrawList->AddRect(pos, pos + size, GetColorU32(ImGuiCol_BorderShadow), style.ChildRounding, 0, style.ChildBorderSize);
            window->DrawList->AddRect(pos + ImVec2(style.ChildBorderSize, style.ChildBorderSize), pos + size - ImVec2(style.ChildBorderSize, style.ChildBorderSize), GetColorU32(ImGuiCol_Border), style.ChildRounding, 0, style.ChildBorderSize);
        }

        if (has_label)
        {
            ImVec2 label_pos = ImVec2(pos.x + style.WindowPadding.x, pos.y - label_offset_y);

            // Label background
			// FIXME, we can just draw the border line by line, coz in some cases where the child bg has transparency, the label bg will be visible, which is not what we want
            window->DrawList->AddRectFilled(label_pos + ImVec2(-3, label_offset_y), label_pos + label_size + ImVec2(2, 0), bg_col);

            // This part is a bit wild
            // First we handle the removal of text after the double #
            const char* text_display_end = FindRenderedTextEnd(label, (const char*)0);

            // We first draw the top half of text out of our child via our parrent window drawlist
            window->DrawList->AddText(label_pos, GetColorU32(ImGuiCol_Text), label, text_display_end);

            // Then we draw the inside version of label in child, coz it gets clipped
            parent_window->DrawList->AddText(label_pos, GetColorU32(ImGuiCol_Text), label, text_display_end);
        }
    }

    SetCursorPos(ImVec2(style.ChildBorderSize, style.ChildBorderSize) * 2.0f);
    PushStyleVar(ImGuiStyleVar_WindowPadding, (child_style ? style.ChildPadding : style.WindowPadding) - ImVec2(style.ChildBorderSize, style.ChildBorderSize) * 2.0f);
    ImGui::BeginChild((std::string(label) + "::body").c_str(), ImGui::GetWindowSize() - ImVec2(style.ChildBorderSize * 3.0f, style.ChildBorderSize * 4.0f), ImGuiChildFlags_AlwaysUseWindowPadding, ImGuiWindowFlags_NoBackground);
    PopStyleVar();

    ImGuiWindow* second_window = GetCurrentWindow();
    ImVec2 pos = second_window->Pos;
    ImVec2 size = second_window->Size;
	second_window->DrawList->PushClipRect(ImVec2(pos.x, pos.y + label_padding_y), pos + size, true);

    PushStyleVar(ImGuiStyleVar_ItemSpacing, child_style ? style.ItemInnerSpacing : style.ItemSpacing);
    PushItemWidth(ImGui::GetContentRegionAvail().x);

    return true;
}

void ImAdd::EndChild()
{
    PopItemWidth();
    PopStyleVar();
    ImGui::EndChild();

    ImGuiWindow* second_window = GetCurrentWindow();
    second_window->DrawList->PopClipRect();

    ImGui::EndChild();
}

bool ImAdd::KeyBind(const char* str_id, ImGuiKey* k)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems)
        return false;

    ImGuiContext& g = *GImGui;
    ImGuiIO& io = g.IO;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(str_id);

    ImVec2 pos = window->DC.CursorPos;

    char buf_display[32] = "Unbinded";

    bool is_selecing = false;

    if (*k != 0 && g.ActiveId != id)
    {
        strcpy_s(buf_display, sizeof buf_display, std::string("[" + std::string(GetKeyName(*k)) + "]").c_str());
    }
    else if (g.ActiveId == id)
    {
        is_selecing = true;
        strcpy_s(buf_display, sizeof buf_display, "[...]");
    }

    ImVec2 buf_display_size = ImGui::CalcTextSize(buf_display, NULL, true);

    const ImVec2 size = ImVec2(CalcKeyBindWidth(*k), g.FontSize);
    const ImRect frame_bb(pos, pos + size);
    const ImRect total_bb(pos, frame_bb.Max);

    ItemSize(total_bb);
    if (!ItemAdd(total_bb, id))
        return false;

    const bool hovered = ItemHoverable(frame_bb, id, 0);

    if (hovered)
    {
        SetHoveredID(id);
        g.MouseCursor = ImGuiMouseCursor_Hand;
    }

    const bool user_clicked = hovered && IsMouseClicked(ImGuiMouseButton_Left);
    if (user_clicked)
    {
        SetActiveID(id, window);
        FocusWindow(window);
    }
    else if (IsMouseClicked(ImGuiMouseButton_Left))
    {
        if (g.ActiveId == id)
            ClearActiveID();
    }

    bool value_changed = false;
    int key = *k;

    if (hovered && IsMouseClicked(ImGuiMouseButton_Left))
    {
        if (g.ActiveId != id)
        {
            // Start capturing
            memset(io.MouseDown, 0, sizeof(io.MouseDown));
            SetActiveID(id, window);
            FocusWindow(window);
        }
    }

    if (IsMouseClicked(ImGuiMouseButton_Left) && g.ActiveId == id && !hovered)
    {
        // Clicked outside - cancel
        ClearActiveID();
    }

    // Handle key capture
    if (g.ActiveId == id)
    {
        // Check keyboard keys if no mouse button was pressed
        if (!value_changed)
        {
            // Check all possible keys
            for (int i = ImGuiKey_NamedKey_BEGIN; i < ImGuiKey_NamedKey_END; i++) // only named keyboard/gamepad keys
            {
                ImGuiKey key_test = (ImGuiKey)i;

                // Skip mouse inputs
                if ((key_test >= ImGuiKey_MouseLeft && key_test <= ImGuiKey_MouseWheelY) || key_test == ImGuiKey_Escape)
                    continue;

                if (IsKeyPressed(key_test)) // Pressed, not Down, avoids "instant bind"
                {
                    *k = key_test;
                    value_changed = true;
                    ClearActiveID();
                    break;
                }
            }
        }

        // Escape cancels
        if (IsKeyPressed(ImGuiKey_Escape))
        {
            ClearActiveID();
        }
    }

    // Render

    ImGui::RenderNavHighlight(total_bb, id);

    PushStyleColor(ImGuiCol_Text, style.Colors[ImGuiCol_TextDisabled]);
    RenderText(pos + ImVec2(size.x - buf_display_size.x, 0.0f), buf_display);
    PopStyleColor();

    return value_changed;
}

bool ImAdd::InputText(const char* placeholder, char* buf, size_t buf_size, ImGuiInputTextFlags flags, ImGuiInputTextCallback callback, void* user_data)
{
    IM_ASSERT(!(flags & ImGuiInputTextFlags_Multiline)); // call InputTextMultiline()

    ImGuiContext& g = *GImGui;
    ImGuiWindow* window = g.CurrentWindow;

    const ImVec2 pos = window->DC.CursorPos;
    const ImVec2 size(CalcItemWidth(), GetFrameHeight());
    const ImVec2 placeholder_size = CalcTextSize(placeholder, NULL, true);

    static bool active = false;

    RenderFrame(pos, pos + size, GetColorU32(ImGuiCol_ButtonActive), false, false, false, g.Style.FrameRounding);
    //window->DrawList->AddRectFilledMultiColorRounded(pos, pos + size, GetColorU32(ImGuiCol_ButtonShadow), GetColorU32(ImGuiCol_ButtonShadow), GetColorU32(ImGuiCol_ButtonShadow, 0.0f), GetColorU32(ImGuiCol_ButtonShadow, 0.0f), g.Style.FrameRounding);
    PushStyleColor(ImGuiCol_Border, g.Style.Colors[active ? ImGuiCol_HeaderActive : ImGuiCol_Border]);
    RenderFrameBorder(pos, pos + size, false, true, g.Style.FrameRounding);
    PopStyleColor();
    RenderFrameBorder(pos + ImVec2(g.Style.FrameBorderSize, g.Style.FrameBorderSize) * 2.0f, pos + size - ImVec2(g.Style.FrameBorderSize, g.Style.FrameBorderSize) * 2.0f, true, false, g.Style.FrameRounding);

    PushStyleColor(ImGuiCol_BorderShadow, ImVec4());
    PushStyleColor(ImGuiCol_Border, ImVec4());
    PushStyleColor(ImGuiCol_FrameBg, ImVec4());
    bool result = InputTextEx(std::string("##" + std::string(placeholder)).c_str(), NULL, buf, (int)buf_size, ImVec2(0, 0), flags, callback, user_data);
    PopStyleColor(3);

    active = IsItemActive();

    if (strlen(buf) == 0 && !active)
    {
        PushStyleColor(ImGuiCol_Text, g.Style.Colors[ImGuiCol_TextDisabled]);
        RenderText(pos + g.Style.FramePadding, placeholder);
        PopStyleColor();
    }

    return result;
}

void ImAdd::RenderArrow(ImDrawList* draw_list, ImVec2 pos, ImU32 col, float sz, ImGuiDir direction)
{
    if (direction < 0 || direction >= ImGuiDir_COUNT)
        return;

    draw_list->PathClear();

    float half = sz * 0.5f;
    float pad_x = sz * 0.3f;
    float pad_y = sz * 0.4f;

    switch (direction)
    {
    case ImGuiDir_Down:
        draw_list->PathLineTo(pos + ImVec2(pad_x, pad_y));
        draw_list->PathLineTo(pos + ImVec2(half, sz - pad_y));
        draw_list->PathLineTo(pos + ImVec2(sz - pad_x, pad_y));
        break;

    case ImGuiDir_Up:
        draw_list->PathLineTo(pos + ImVec2(pad_x, sz - pad_y));
        draw_list->PathLineTo(pos + ImVec2(half, pad_y));
        draw_list->PathLineTo(pos + ImVec2(sz - pad_x, sz - pad_y));
        break;

    case ImGuiDir_Right:
        draw_list->PathLineTo(pos + ImVec2(pad_y, pad_x));
        draw_list->PathLineTo(pos + ImVec2(sz - pad_y, half));
        draw_list->PathLineTo(pos + ImVec2(pad_y, sz - pad_x));
        break;

    case ImGuiDir_Left:
        draw_list->PathLineTo(pos + ImVec2(sz - pad_y, pad_x));
        draw_list->PathLineTo(pos + ImVec2(pad_y, half));
        draw_list->PathLineTo(pos + ImVec2(sz - pad_y, sz - pad_x));
        break;
    }

    draw_list->PathFillConvex(col);
}

void ImAdd::RenderCheckMark(ImDrawList* draw_list, ImVec2 pos, ImU32 col, float sz)
{
    //float thickness = ImMax(sz / 5.0f, 1.0f);
    float thickness = 1.5f;

    sz -= thickness * 0.5f;
    pos += ImVec2(thickness * 0.25f, thickness * 0.25f);

    float third = sz / 3.0f;
    float bx = pos.x + third;
    float by = pos.y + sz - third * 0.5f;
    draw_list->PathLineTo(ImVec2(bx - third, by - third));
    draw_list->PathLineTo(ImVec2(bx, by));
    draw_list->PathLineTo(ImVec2(bx + third * 2.0f, by - third * 2.0f));
    draw_list->PathStroke(col, 0, thickness);
}

void ImAdd::RenderText(ImVec2 pos, const char* text, const char* text_end, bool hide_text_after_hash, bool has_outlines)
{
    ImGuiContext& g = *GImGui;

    if (has_outlines)
    {
        PushStyleColor(ImGuiCol_Text, g.Style.Colors[ImGuiCol_BorderShadow]);

        ImGui::RenderText(pos + ImVec2(0, 1), text, text_end, hide_text_after_hash);
        ImGui::RenderText(pos + ImVec2(0, -1), text, text_end, hide_text_after_hash);
        ImGui::RenderText(pos + ImVec2(1, 0), text, text_end, hide_text_after_hash);
        ImGui::RenderText(pos + ImVec2(-1, 0), text, text_end, hide_text_after_hash);
        ImGui::RenderText(pos + ImVec2(1, 1), text, text_end, hide_text_after_hash);
        ImGui::RenderText(pos + ImVec2(-1, -1), text, text_end, hide_text_after_hash);
        ImGui::RenderText(pos + ImVec2(1, -1), text, text_end, hide_text_after_hash);
        ImGui::RenderText(pos + ImVec2(-1, 1), text, text_end, hide_text_after_hash);

        PopStyleColor();
    }

    ImGui::RenderText(pos, text, text_end, hide_text_after_hash);

#ifdef IMADD_ENABLE_DEBUG_RENDER
    RenderDebugFrame(ImRect(pos, pos + CalcTextSize(text, text_end, hide_text_after_hash)));
#endif
}

void ImAdd::RenderFrame(ImVec2 p_min, ImVec2 p_max, ImU32 fill_col, bool borders, bool shadows, bool inverted, float rounding, ImDrawFlags draw_flags)
{
    ImGuiContext& g = *GImGui;
    ImGuiWindow* window = g.CurrentWindow;

    window->DrawList->AddRectFilled(p_min, p_max, fill_col, rounding, draw_flags);

    const float border_size = g.Style.FrameBorderSize;
    if (borders && border_size > 0.0f)
    {
        RenderFrameBorder(p_min, p_max, inverted, shadows, rounding, draw_flags);
    }
}

void ImAdd::RenderFrameBorder(ImVec2 p_min, ImVec2 p_max, bool inverted, bool shadow, float rounding, ImDrawFlags draw_flags)
{
    ImGuiContext& g = *GImGui;
    ImGuiWindow* window = g.CurrentWindow;

    const float border_size = g.Style.FrameBorderSize;
    if (border_size > 0.0f)
    {
        window->DrawList->AddRect(p_min, p_max, GetColorU32((shadow || inverted) ? ImGuiCol_BorderShadow : ImGuiCol_Border), rounding, draw_flags, border_size);

        if (shadow)
        {
            window->DrawList->AddRect(p_min + ImVec2(1, 1), p_max - ImVec2(1, 1), GetColorU32(inverted ? ImGuiCol_BorderShadow : ImGuiCol_Border), rounding, draw_flags, border_size);
        }
    }

#ifdef IMADD_ENABLE_DEBUG_RENDER
    RenderDebugFrame(ImRect(p_min, p_max));
#endif
}

void ImAdd::RenderDebugFrame(const ImRect& bb)
{
    ImGuiContext& g = *GImGui;
    ImGuiWindow* window = g.CurrentWindow;

	window->DrawList->AddRect(bb.Min, bb.Max, GetColorU32(ImGuiCol_NavHighlight));
}

void ImAdd::RenderNavCursor(const ImRect& bb, ImGuiID id, ImGuiNavRenderCursorFlags flags)
{
    ImGui::RenderNavCursor(bb, id, flags);

#ifdef IMADD_ENABLE_DEBUG_RENDER
	RenderDebugFrame(bb);
#endif
}