#include "StandardView.hpp"
#include "ThemeManager.hpp"

StandardView::StandardView() {}

void StandardView::buttonEventHandler(lv_event_t* e) {
    lv_obj_t* btn = lv_event_get_target_obj(e);
    StandardView* self = static_cast<StandardView*>(lv_event_get_user_data(e));
    if (!self || !self->m_onButtonClicked) return;

    const char* txt = (const char*)lv_obj_get_user_data(btn);
    if (txt) {
        self->m_onButtonClicked(std::string(txt));
    }
}

lv_obj_t* StandardView::create(lv_obj_t* parent) {
    m_container = lv_obj_create(parent);
    lv_obj_remove_style_all(m_container);
    lv_obj_set_size(m_container, lv_pct(100), lv_pct(100));
    lv_obj_set_flex_flow(m_container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(m_container, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(m_container, 8, 0);
    lv_obj_set_style_pad_row(m_container, 6, 0);

    // 1. Display Screen (Card)
    lv_obj_t* displayCard = lv_obj_create(m_container);
    lv_obj_add_style(displayCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(displayCard, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(displayCard, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(displayCard, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_END);
    lv_obj_set_style_pad_all(displayCard, 10, 0);
    lv_obj_set_style_min_height(displayCard, 85, 0);

    m_labelExpression = lv_label_create(displayCard);
    lv_label_set_text(m_labelExpression, "");
    lv_obj_set_style_text_color(m_labelExpression, ThemeManager::getInstance().getColorTextMuted(), 0);
    lv_obj_set_style_text_font(m_labelExpression, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_align(m_labelExpression, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_set_width(m_labelExpression, lv_pct(100));

    m_labelDisplay = lv_label_create(displayCard);
    lv_label_set_text(m_labelDisplay, "0");
    lv_obj_set_style_text_color(m_labelDisplay, ThemeManager::getInstance().getColorText(), 0);
    lv_obj_set_style_text_font(m_labelDisplay, &lv_font_montserrat_32, 0);
    lv_obj_set_style_text_align(m_labelDisplay, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_set_width(m_labelDisplay, lv_pct(100));

    // 2. Memory Bar
    lv_obj_t* memBar = lv_obj_create(m_container);
    lv_obj_remove_style_all(memBar);
    lv_obj_set_size(memBar, lv_pct(100), 28);
    lv_obj_set_flex_flow(memBar, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(memBar, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    const char* memButtons[] = {"MC", "MR", "M+", "M-", "MS"};
    for (const char* mTxt : memButtons) {
        lv_obj_t* mBtn = lv_button_create(memBar);
        lv_obj_remove_style_all(mBtn);
        lv_obj_set_size(mBtn, lv_pct(18), 26);
        lv_obj_set_style_bg_opa(mBtn, LV_OPA_TRANSP, 0);
        lv_obj_set_style_radius(mBtn, 4, 0);
        lv_obj_set_user_data(mBtn, (void*)mTxt);
        lv_obj_add_event_cb(mBtn, buttonEventHandler, LV_EVENT_CLICKED, this);

        lv_obj_t* mLbl = lv_label_create(mBtn);
        lv_label_set_text(mLbl, mTxt);
        lv_obj_set_style_text_font(mLbl, &lv_font_montserrat_12, 0);
        lv_obj_set_style_text_color(mLbl, ThemeManager::getInstance().getColorTextMuted(), 0);
        lv_obj_center(mLbl);

        if (std::string(mTxt) == "MC") m_btnMC = mBtn;
        if (std::string(mTxt) == "MR") m_btnMR = mBtn;
    }

    // 3. Keypad Grid Container
    lv_obj_t* gridContainer = lv_obj_create(m_container);
    lv_obj_remove_style_all(gridContainer);
    lv_obj_set_size(gridContainer, lv_pct(100), lv_pct(100));
    lv_obj_set_flex_grow(gridContainer, 1);
    lv_obj_set_flex_flow(gridContainer, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(gridContainer, 4, 0);

    struct KeyDef {
        const char* text;
        bool isOp;
        bool isAccent;
    };

    const std::vector<std::vector<KeyDef>> rows = {
        { {"%", true, false}, {"CE", true, false}, {"C", true, false}, {"DEL", true, false} },
        { {"1/x", true, false}, {"x^2", true, false}, {"sqrt", true, false}, {"/", true, false} },
        { {"7", false, false}, {"8", false, false}, {"9", false, false}, {"*", true, false} },
        { {"4", false, false}, {"5", false, false}, {"6", false, false}, {"-", true, false} },
        { {"1", false, false}, {"2", false, false}, {"3", false, false}, {"+", true, false} },
        { {"+/-", false, false}, {"0", false, false}, {".", false, false}, {"=", false, true} }
    };

    for (const auto& row : rows) {
        lv_obj_t* rowObj = lv_obj_create(gridContainer);
        lv_obj_remove_style_all(rowObj);
        lv_obj_set_size(rowObj, lv_pct(100), lv_pct(16));
        lv_obj_set_flex_flow(rowObj, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(rowObj, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_set_style_pad_column(rowObj, 4, 0);

        for (const auto& key : row) {
            lv_obj_t* btn = lv_button_create(rowObj);
            lv_obj_set_size(btn, lv_pct(23), lv_pct(100));
            lv_obj_set_user_data(btn, (void*)key.text);
            lv_obj_add_event_cb(btn, buttonEventHandler, LV_EVENT_CLICKED, this);

            if (key.isAccent) {
                lv_obj_add_style(btn, ThemeManager::getInstance().getBtnAccentStyle(), 0);
            } else if (key.isOp) {
                lv_obj_add_style(btn, ThemeManager::getInstance().getBtnOpStyle(), 0);
            } else {
                lv_obj_add_style(btn, ThemeManager::getInstance().getBtnNumStyle(), 0);
            }

            lv_obj_t* lbl = lv_label_create(btn);
            if (std::string(key.text) == "DEL") lv_label_set_text(lbl, LV_SYMBOL_BACKSPACE);
            else if (std::string(key.text) == "sqrt") lv_label_set_text(lbl, "sqrt");
            else if (std::string(key.text) == "x^2") lv_label_set_text(lbl, "x^2");
            else if (std::string(key.text) == "*") lv_label_set_text(lbl, "x");
            else if (std::string(key.text) == "/") lv_label_set_text(lbl, "/");
            else if (std::string(key.text) == "-") lv_label_set_text(lbl, "-");
            else lv_label_set_text(lbl, key.text);

            lv_obj_center(lbl);
        }
    }

    return m_container;
}

void StandardView::updateDisplay(const std::string& expression, const std::string& displayVal, bool hasMemory) {
    if (m_labelExpression) lv_label_set_text(m_labelExpression, expression.c_str());
    if (m_labelDisplay) lv_label_set_text(m_labelDisplay, displayVal.c_str());

    if (m_btnMC && m_btnMR) {
        lv_color_t clr = hasMemory ? ThemeManager::getInstance().getColorAccentHover() : ThemeManager::getInstance().getColorTextMuted();
        lv_obj_t* lblMC = lv_obj_get_child(m_btnMC, 0);
        lv_obj_t* lblMR = lv_obj_get_child(m_btnMR, 0);
        if (lblMC) lv_obj_set_style_text_color(lblMC, clr, 0);
        if (lblMR) lv_obj_set_style_text_color(lblMR, clr, 0);
    }
}
