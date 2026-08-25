#include "ScientificView.hpp"
#include "ThemeManager.hpp"
#include "../models/SettingsModel.hpp"
#include <sstream>
#include <iomanip>

ScientificView::ScientificView() {}

void ScientificView::sciButtonEventHandler(lv_event_t* e) {
    lv_obj_t* btn = lv_event_get_target_obj(e);
    ScientificView* self = static_cast<ScientificView*>(lv_event_get_user_data(e));
    if (!self || !self->m_onSciKeyClicked) return;

    const char* txt = (const char*)lv_obj_get_user_data(btn);
    if (txt) {
        self->m_onSciKeyClicked(std::string(txt));
    }
}

void ScientificView::matrixCalcEventHandler(lv_event_t* e) {
    ScientificView* self = static_cast<ScientificView*>(lv_event_get_user_data(e));
    lv_obj_t* btn = lv_event_get_target_obj(e);
    if (!self || !btn) return;

    const char* op = (const char*)lv_obj_get_user_data(btn);
    if (!op) return;

    int dim = 3;
    if (self->m_dropdownMatrixDim) {
        dim = (lv_dropdown_get_selected(self->m_dropdownMatrixDim) == 0) ? 2 : 3;
    }

    Matrix matA(dim, dim);
    Matrix matB(dim, dim);

    for (int r = 0; r < dim; ++r) {
        for (int c = 0; c < dim; ++c) {
            const char* txtA = lv_textarea_get_text(self->m_matrixAInputs[r][c]);
            const char* txtB = lv_textarea_get_text(self->m_matrixBInputs[r][c]);
            try { matA.data[r][c] = (txtA && *txtA) ? std::stod(txtA) : 0.0; } catch (...) {}
            try { matB.data[r][c] = (txtB && *txtB) ? std::stod(txtB) : 0.0; } catch (...) {}
        }
    }

    bool ok = true;
    std::string err;
    std::ostringstream ss;

    std::string opStr(op);
    if (opStr == "A+B") {
        Matrix res = ScientificModel::matrixAdd(matA, matB, ok, err);
        if (ok) {
            ss << "Hasil Penjumlahan (A + B):\n";
            for (int r = 0; r < dim; ++r) {
                ss << "[ ";
                for (int c = 0; c < dim; ++c) ss << SettingsModel::getInstance().formatNumber(res.data[r][c]) << "  ";
                ss << "]\n";
            }
        }
    } else if (opStr == "A-B") {
        Matrix res = ScientificModel::matrixSub(matA, matB, ok, err);
        if (ok) {
            ss << "Hasil Pengurangan (A - B):\n";
            for (int r = 0; r < dim; ++r) {
                ss << "[ ";
                for (int c = 0; c < dim; ++c) ss << SettingsModel::getInstance().formatNumber(res.data[r][c]) << "  ";
                ss << "]\n";
            }
        }
    } else if (opStr == "AxB") {
        Matrix res = ScientificModel::matrixMul(matA, matB, ok, err);
        if (ok) {
            ss << "Hasil Perkalian (A x B):\n";
            for (int r = 0; r < dim; ++r) {
                ss << "[ ";
                for (int c = 0; c < dim; ++c) ss << SettingsModel::getInstance().formatNumber(res.data[r][c]) << "  ";
                ss << "]\n";
            }
        }
    } else if (opStr == "detA") {
        double d = ScientificModel::matrixDeterminant(matA, ok, err);
        if (ok) ss << "Determinan Matriks A: |A| = " << SettingsModel::getInstance().formatNumber(d);
    } else if (opStr == "detB") {
        double d = ScientificModel::matrixDeterminant(matB, ok, err);
        if (ok) ss << "Determinan Matriks B: |B| = " << SettingsModel::getInstance().formatNumber(d);
    } else if (opStr == "invA") {
        Matrix inv = ScientificModel::matrixInverse(matA, ok, err);
        if (ok) {
            ss << "Invers Matriks A (A^-1):\n";
            for (int r = 0; r < dim; ++r) {
                ss << "[ ";
                for (int c = 0; c < dim; ++c) ss << SettingsModel::getInstance().formatNumber(inv.data[r][c]) << "  ";
                ss << "]\n";
            }
        }
    } else if (opStr == "transA") {
        Matrix tr = ScientificModel::matrixTranspose(matA);
        ss << "Transpose Matriks A (A^T):\n";
        for (int r = 0; r < dim; ++r) {
            ss << "[ ";
            for (int c = 0; c < dim; ++c) ss << SettingsModel::getInstance().formatNumber(tr.data[r][c]) << "  ";
            ss << "]\n";
        }
    }

    if (!ok) ss << "Error: " << err;
    if (self->m_labelMatrixResult) {
        lv_label_set_text(self->m_labelMatrixResult, ss.str().c_str());
    }
}

void ScientificView::vectorCalcEventHandler(lv_event_t* e) {
    ScientificView* self = static_cast<ScientificView*>(lv_event_get_user_data(e));
    lv_obj_t* btn = lv_event_get_target_obj(e);
    if (!self || !btn) return;

    const char* op = (const char*)lv_obj_get_user_data(btn);
    if (!op) return;

    auto parse = [](lv_obj_t* ta) -> double {
        if (!ta) return 0.0;
        const char* t = lv_textarea_get_text(ta);
        try { return (t && *t) ? std::stod(t) : 0.0; } catch (...) { return 0.0; }
    };

    Vector3D u(parse(self->m_taUx), parse(self->m_taUy), parse(self->m_taUz));
    Vector3D v(parse(self->m_taVx), parse(self->m_taVy), parse(self->m_taVz));

    std::string opStr(op);
    std::ostringstream ss;

    if (opStr == "U+V") {
        Vector3D res = ScientificModel::vectorAdd(u, v);
        ss << "U + V = (" << res.x << ", " << res.y << ", " << res.z << ")";
    } else if (opStr == "U-V") {
        Vector3D res = ScientificModel::vectorSub(u, v);
        ss << "U - V = (" << res.x << ", " << res.y << ", " << res.z << ")";
    } else if (opStr == "dot") {
        double d = ScientificModel::vectorDot(u, v);
        ss << "Dot Product (U . V) = " << SettingsModel::getInstance().formatNumber(d);
    } else if (opStr == "cross") {
        Vector3D c = ScientificModel::vectorCross(u, v);
        ss << "Cross Product (U x V) = (" << c.x << ", " << c.y << ", " << c.z << ")";
    } else if (opStr == "mag") {
        double magU = ScientificModel::vectorMagnitude(u);
        double magV = ScientificModel::vectorMagnitude(v);
        ss << "Panjang |U| = " << SettingsModel::getInstance().formatNumber(magU) << "\n"
           << "Panjang |V| = " << SettingsModel::getInstance().formatNumber(magV);
    } else if (opStr == "angle") {
        bool ok = true;
        double ang = ScientificModel::vectorAngle(u, v, ok);
        if (ok) {
            ss << "Sudut antara U & V = " << SettingsModel::getInstance().formatNumber(ang)
               << (SettingsModel::getInstance().getAngleUnit() == AngleUnit::Degrees ? " deg" : " rad");
        } else {
            ss << "Error: Salah satu vektor memiliki panjang 0";
        }
    }

    if (self->m_labelVectorResult) {
        lv_label_set_text(self->m_labelVectorResult, ss.str().c_str());
    }
}

void ScientificView::equationCalcEventHandler(lv_event_t* e) {
    ScientificView* self = static_cast<ScientificView*>(lv_event_get_user_data(e));
    lv_obj_t* btn = lv_event_get_target_obj(e);
    if (!self || !btn) return;

    const char* type = (const char*)lv_obj_get_user_data(btn);
    if (!type) return;

    auto parse = [](lv_obj_t* ta) -> double {
        if (!ta) return 0.0;
        const char* t = lv_textarea_get_text(ta);
        try { return (t && *t) ? std::stod(t) : 0.0; } catch (...) { return 0.0; }
    };

    if (std::string(type) == "solveQuad") {
        double a = parse(self->m_taQuadA);
        double b = parse(self->m_taQuadB);
        double c = parse(self->m_taQuadC);
        QuadraticResult res = ScientificModel::solveQuadratic(a, b, c);

        std::ostringstream ss;
        ss << "Persamaan: " << a << "x^2 + " << b << "x + " << c << " = 0\n";
        ss << "Diskriminan (D) = " << res.discriminant << "\nStatus: " << res.message << "\n";
        if (res.hasRealRoots) {
            ss << "x1 = " << SettingsModel::getInstance().formatNumber(res.root1_real) << "\n";
            ss << "x2 = " << SettingsModel::getInstance().formatNumber(res.root2_real);
        } else {
            ss << "x1 = " << SettingsModel::getInstance().formatNumber(res.root1_real) << " + "
               << SettingsModel::getInstance().formatNumber(res.root1_imag) << " i\n";
            ss << "x2 = " << SettingsModel::getInstance().formatNumber(res.root2_real) << " - "
               << SettingsModel::getInstance().formatNumber(res.root2_imag) << " i";
        }
        if (self->m_labelQuadResult) lv_label_set_text(self->m_labelQuadResult, ss.str().c_str());
    } else if (std::string(type) == "solveLin2") {
        double a1 = parse(self->m_taLin2_a1);
        double b1 = parse(self->m_taLin2_b1);
        double c1 = parse(self->m_taLin2_c1);
        double a2 = parse(self->m_taLin2_a2);
        double b2 = parse(self->m_taLin2_b2);
        double c2 = parse(self->m_taLin2_c2);

        LinearSystem2Result res = ScientificModel::solveLinear2(a1, b1, c1, a2, b2, c2);
        std::ostringstream ss;
        if (res.hasSolution) {
            ss << "Solusi Sistem Linier:\n";
            ss << "x = " << SettingsModel::getInstance().formatNumber(res.x) << "\n";
            ss << "y = " << SettingsModel::getInstance().formatNumber(res.y);
        } else {
            ss << "Status: " << res.message;
        }
        if (self->m_labelLin2Result) lv_label_set_text(self->m_labelLin2Result, ss.str().c_str());
    }
}

lv_obj_t* ScientificView::create(lv_obj_t* parent) {
    m_container = lv_obj_create(parent);
    lv_obj_remove_style_all(m_container);
    lv_obj_set_size(m_container, lv_pct(100), lv_pct(100));

    // Tabview
    m_tabview = lv_tabview_create(m_container);
    lv_tabview_set_tab_bar_position(m_tabview, LV_DIR_TOP);
    lv_tabview_set_tab_bar_size(m_tabview, 40);

    lv_obj_t* tab1 = lv_tabview_add_tab(m_tabview, "Sains");
    lv_obj_t* tab2 = lv_tabview_add_tab(m_tabview, "Matriks");
    lv_obj_t* tab3 = lv_tabview_add_tab(m_tabview, "Vektor");
    lv_obj_t* tab4 = lv_tabview_add_tab(m_tabview, "Persamaan");

    buildMathTab(tab1);
    buildMatrixTab(tab2);
    buildVectorTab(tab3);
    buildEquationTab(tab4);

    return m_container;
}

void ScientificView::buildMathTab(lv_obj_t* parent) {
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 6, 0);
    lv_obj_set_style_pad_row(parent, 4, 0);

    // Display
    lv_obj_t* displayCard = lv_obj_create(parent);
    lv_obj_add_style(displayCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(displayCard, lv_pct(100), 75);
    lv_obj_set_flex_flow(displayCard, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(displayCard, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_END);

    m_labelSciExpr = lv_label_create(displayCard);
    lv_label_set_text(m_labelSciExpr, "");
    lv_obj_set_style_text_color(m_labelSciExpr, ThemeManager::getInstance().getColorTextMuted(), 0);
    lv_obj_set_style_text_font(m_labelSciExpr, &lv_font_montserrat_12, 0);

    m_labelSciDisplay = lv_label_create(displayCard);
    lv_label_set_text(m_labelSciDisplay, "0");
    lv_obj_set_style_text_color(m_labelSciDisplay, ThemeManager::getInstance().getColorText(), 0);
    lv_obj_set_style_text_font(m_labelSciDisplay, &lv_font_montserrat_24, 0);

    // Sci Keypad Grid
    lv_obj_t* gridContainer = lv_obj_create(parent);
    lv_obj_remove_style_all(gridContainer);
    lv_obj_set_size(gridContainer, lv_pct(100), lv_pct(100));
    lv_obj_set_flex_grow(gridContainer, 1);
    lv_obj_set_flex_flow(gridContainer, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(gridContainer, 3, 0);

    const std::vector<std::vector<const char*>> sciRows = {
        { "sin", "cos", "tan", "ln", "log", "C" },
        { "asin", "acos", "atan", "e^x", "10^x", "DEL" },
        { "sinh", "cosh", "tanh", "x^y", "n!", "/" },
        { "pi", "e", "7", "8", "9", "*" },
        { "sqrt", "cbrt", "4", "5", "6", "-" },
        { "GCD", "LCM", "1", "2", "3", "+" },
        { "(", ")", "+/-", "0", ".", "=" }
    };

    for (const auto& row : sciRows) {
        lv_obj_t* rowObj = lv_obj_create(gridContainer);
        lv_obj_remove_style_all(rowObj);
        lv_obj_set_size(rowObj, lv_pct(100), lv_pct(13));
        lv_obj_set_flex_flow(rowObj, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(rowObj, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_set_style_pad_column(rowObj, 3, 0);

        for (const char* key : row) {
            lv_obj_t* btn = lv_button_create(rowObj);
            lv_obj_set_size(btn, lv_pct(16), lv_pct(100));
            lv_obj_set_user_data(btn, (void*)key);
            lv_obj_add_event_cb(btn, sciButtonEventHandler, LV_EVENT_CLICKED, this);

            if (std::string(key) == "=") {
                lv_obj_add_style(btn, ThemeManager::getInstance().getBtnAccentStyle(), 0);
            } else if (std::isdigit(key[0]) || std::string(key) == ".") {
                lv_obj_add_style(btn, ThemeManager::getInstance().getBtnNumStyle(), 0);
            } else {
                lv_obj_add_style(btn, ThemeManager::getInstance().getBtnOpStyle(), 0);
            }

            lv_obj_t* lbl = lv_label_create(btn);
            if (std::string(key) == "DEL") lv_label_set_text(lbl, LV_SYMBOL_BACKSPACE);
            else lv_label_set_text(lbl, key);
            lv_obj_set_style_text_font(lbl, &lv_font_montserrat_12, 0);
            lv_obj_center(lbl);
        }
    }
}

void ScientificView::buildMatrixTab(lv_obj_t* parent) {
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 10, 0);
    lv_obj_set_style_pad_row(parent, 10, 0);

    // Dim selector
    lv_obj_t* topRow = lv_obj_create(parent);
    lv_obj_remove_style_all(topRow);
    lv_obj_set_size(topRow, lv_pct(100), 36);
    lv_obj_set_flex_flow(topRow, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(topRow, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t* lblDim = lv_label_create(topRow);
    lv_label_set_text(lblDim, "Dimensi Matriks: ");

    m_dropdownMatrixDim = lv_dropdown_create(topRow);
    lv_dropdown_set_options(m_dropdownMatrixDim, "2 x 2\n3 x 3");
    lv_dropdown_set_selected(m_dropdownMatrixDim, 1);

    // Matrix inputs container
    lv_obj_t* matricesRow = lv_obj_create(parent);
    lv_obj_remove_style_all(matricesRow);
    lv_obj_set_size(matricesRow, lv_pct(100), 120);
    lv_obj_set_flex_flow(matricesRow, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(matricesRow, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    // Mat A
    lv_obj_t* cardA = lv_obj_create(matricesRow);
    lv_obj_add_style(cardA, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(cardA, lv_pct(48), lv_pct(100));
    lv_obj_set_flex_flow(cardA, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(cardA, 4, 0);

    lv_obj_t* lblA = lv_label_create(cardA);
    lv_label_set_text(lblA, "Matriks A");
    lv_obj_set_style_text_color(lblA, ThemeManager::getInstance().getColorAccentHover(), 0);

    for (int r = 0; r < 3; ++r) {
        lv_obj_t* rObj = lv_obj_create(cardA);
        lv_obj_remove_style_all(rObj);
        lv_obj_set_size(rObj, lv_pct(100), 24);
        lv_obj_set_flex_flow(rObj, LV_FLEX_FLOW_ROW);
        for (int c = 0; c < 3; ++c) {
            m_matrixAInputs[r][c] = lv_textarea_create(rObj);
            lv_obj_add_style(m_matrixAInputs[r][c], ThemeManager::getInstance().getInputStyle(), 0);
            lv_obj_set_size(m_matrixAInputs[r][c], lv_pct(32), 22);
            lv_textarea_set_text(m_matrixAInputs[r][c], (r == c ? "1" : "0"));
        }
    }

    // Mat B
    lv_obj_t* cardB = lv_obj_create(matricesRow);
    lv_obj_add_style(cardB, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(cardB, lv_pct(48), lv_pct(100));
    lv_obj_set_flex_flow(cardB, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(cardB, 4, 0);

    lv_obj_t* lblB = lv_label_create(cardB);
    lv_label_set_text(lblB, "Matriks B");
    lv_obj_set_style_text_color(lblB, ThemeManager::getInstance().getColorAccentHover(), 0);

    for (int r = 0; r < 3; ++r) {
        lv_obj_t* rObj = lv_obj_create(cardB);
        lv_obj_remove_style_all(rObj);
        lv_obj_set_size(rObj, lv_pct(100), 24);
        lv_obj_set_flex_flow(rObj, LV_FLEX_FLOW_ROW);
        for (int c = 0; c < 3; ++c) {
            m_matrixBInputs[r][c] = lv_textarea_create(rObj);
            lv_obj_add_style(m_matrixBInputs[r][c], ThemeManager::getInstance().getInputStyle(), 0);
            lv_obj_set_size(m_matrixBInputs[r][c], lv_pct(32), 22);
            lv_textarea_set_text(m_matrixBInputs[r][c], (r == c ? "2" : "0"));
        }
    }

    // Matrix Action Buttons
    lv_obj_t* btnRow = lv_obj_create(parent);
    lv_obj_remove_style_all(btnRow);
    lv_obj_set_size(btnRow, lv_pct(100), 38);
    lv_obj_set_flex_flow(btnRow, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(btnRow, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    const char* ops[] = {"A+B", "A-B", "AxB", "detA", "detB", "invA", "transA"};
    for (const char* op : ops) {
        lv_obj_t* btn = lv_button_create(btnRow);
        lv_obj_add_style(btn, ThemeManager::getInstance().getBtnOpStyle(), 0);
        lv_obj_set_size(btn, lv_pct(13), 32);
        lv_obj_set_user_data(btn, (void*)op);
        lv_obj_add_event_cb(btn, matrixCalcEventHandler, LV_EVENT_CLICKED, this);

        lv_obj_t* l = lv_label_create(btn);
        lv_label_set_text(l, op);
        lv_obj_set_style_text_font(l, &lv_font_montserrat_12, 0);
        lv_obj_center(l);
    }

    // Result Card
    lv_obj_t* resCard = lv_obj_create(parent);
    lv_obj_add_style(resCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(resCard, lv_pct(100), 90);

    m_labelMatrixResult = lv_label_create(resCard);
    lv_label_set_text(m_labelMatrixResult, "Hasil kalkulasi matriks akan ditampilkan di sini.");
    lv_obj_set_style_text_font(m_labelMatrixResult, &lv_font_montserrat_14, 0);
}

void ScientificView::buildVectorTab(lv_obj_t* parent) {
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 10, 0);
    lv_obj_set_style_pad_row(parent, 8, 0);

    // Vektor inputs
    lv_obj_t* vecRow = lv_obj_create(parent);
    lv_obj_remove_style_all(vecRow);
    lv_obj_set_size(vecRow, lv_pct(100), 80);
    lv_obj_set_flex_flow(vecRow, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(vecRow, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    // Vector U
    lv_obj_t* cardU = lv_obj_create(vecRow);
    lv_obj_add_style(cardU, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(cardU, lv_pct(48), lv_pct(100));
    lv_obj_set_flex_flow(cardU, LV_FLEX_FLOW_COLUMN);

    lv_obj_t* lblU = lv_label_create(cardU);
    lv_label_set_text(lblU, "Vektor U (x, y, z)");
    lv_obj_set_style_text_color(lblU, ThemeManager::getInstance().getColorAccentHover(), 0);

    lv_obj_t* rU = lv_obj_create(cardU);
    lv_obj_remove_style_all(rU);
    lv_obj_set_size(rU, lv_pct(100), 30);
    lv_obj_set_flex_flow(rU, LV_FLEX_FLOW_ROW);

    m_taUx = lv_textarea_create(rU); lv_obj_add_style(m_taUx, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taUx, lv_pct(32), 26); lv_textarea_set_text(m_taUx, "1");
    m_taUy = lv_textarea_create(rU); lv_obj_add_style(m_taUy, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taUy, lv_pct(32), 26); lv_textarea_set_text(m_taUy, "2");
    m_taUz = lv_textarea_create(rU); lv_obj_add_style(m_taUz, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taUz, lv_pct(32), 26); lv_textarea_set_text(m_taUz, "3");

    // Vector V
    lv_obj_t* cardV = lv_obj_create(vecRow);
    lv_obj_add_style(cardV, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(cardV, lv_pct(48), lv_pct(100));
    lv_obj_set_flex_flow(cardV, LV_FLEX_FLOW_COLUMN);

    lv_obj_t* lblV = lv_label_create(cardV);
    lv_label_set_text(lblV, "Vektor V (x, y, z)");
    lv_obj_set_style_text_color(lblV, ThemeManager::getInstance().getColorAccentHover(), 0);

    lv_obj_t* rV = lv_obj_create(cardV);
    lv_obj_remove_style_all(rV);
    lv_obj_set_size(rV, lv_pct(100), 30);
    lv_obj_set_flex_flow(rV, LV_FLEX_FLOW_ROW);

    m_taVx = lv_textarea_create(rV); lv_obj_add_style(m_taVx, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taVx, lv_pct(32), 26); lv_textarea_set_text(m_taVx, "4");
    m_taVy = lv_textarea_create(rV); lv_obj_add_style(m_taVy, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taVy, lv_pct(32), 26); lv_textarea_set_text(m_taVy, "5");
    m_taVz = lv_textarea_create(rV); lv_obj_add_style(m_taVz, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taVz, lv_pct(32), 26); lv_textarea_set_text(m_taVz, "6");

    // Action buttons
    lv_obj_t* btnRow = lv_obj_create(parent);
    lv_obj_remove_style_all(btnRow);
    lv_obj_set_size(btnRow, lv_pct(100), 38);
    lv_obj_set_flex_flow(btnRow, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(btnRow, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    const char* vecOps[] = {"U+V", "U-V", "dot", "cross", "mag", "angle"};
    for (const char* op : vecOps) {
        lv_obj_t* btn = lv_button_create(btnRow);
        lv_obj_add_style(btn, ThemeManager::getInstance().getBtnOpStyle(), 0);
        lv_obj_set_size(btn, lv_pct(15), 32);
        lv_obj_set_user_data(btn, (void*)op);
        lv_obj_add_event_cb(btn, vectorCalcEventHandler, LV_EVENT_CLICKED, this);

        lv_obj_t* l = lv_label_create(btn);
        lv_label_set_text(l, op);
        lv_obj_set_style_text_font(l, &lv_font_montserrat_12, 0);
        lv_obj_center(l);
    }

    // Result Card
    lv_obj_t* resCard = lv_obj_create(parent);
    lv_obj_add_style(resCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(resCard, lv_pct(100), 80);

    m_labelVectorResult = lv_label_create(resCard);
    lv_label_set_text(m_labelVectorResult, "Hasil kalkulasi vektor akan ditampilkan di sini.");
    lv_obj_set_style_text_font(m_labelVectorResult, &lv_font_montserrat_14, 0);
}

void ScientificView::buildEquationTab(lv_obj_t* parent) {
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 10, 0);
    lv_obj_set_style_pad_row(parent, 10, 0);

    // 1. Quadratic Card
    lv_obj_t* cardQuad = lv_obj_create(parent);
    lv_obj_add_style(cardQuad, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(cardQuad, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(cardQuad, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(cardQuad, 6, 0);

    lv_obj_t* lblQTitle = lv_label_create(cardQuad);
    lv_label_set_text(lblQTitle, "Persamaan Kuadrat: ax^2 + bx + c = 0");
    lv_obj_set_style_text_color(lblQTitle, ThemeManager::getInstance().getColorAccentHover(), 0);

    lv_obj_t* rQ = lv_obj_create(cardQuad);
    lv_obj_remove_style_all(rQ);
    lv_obj_set_size(rQ, lv_pct(100), 32);
    lv_obj_set_flex_flow(rQ, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(rQ, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    m_taQuadA = lv_textarea_create(rQ); lv_obj_add_style(m_taQuadA, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taQuadA, lv_pct(22), 30); lv_textarea_set_text(m_taQuadA, "1");
    m_taQuadB = lv_textarea_create(rQ); lv_obj_add_style(m_taQuadB, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taQuadB, lv_pct(22), 30); lv_textarea_set_text(m_taQuadB, "-5");
    m_taQuadC = lv_textarea_create(rQ); lv_obj_add_style(m_taQuadC, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taQuadC, lv_pct(22), 30); lv_textarea_set_text(m_taQuadC, "6");

    lv_obj_t* btnSolveQ = lv_button_create(rQ);
    lv_obj_add_style(btnSolveQ, ThemeManager::getInstance().getBtnAccentStyle(), 0);
    lv_obj_set_size(btnSolveQ, lv_pct(26), 30);
    lv_obj_set_user_data(btnSolveQ, (void*)"solveQuad");
    lv_obj_add_event_cb(btnSolveQ, equationCalcEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lblSQ = lv_label_create(btnSolveQ);
    lv_label_set_text(lblSQ, "Hitung");
    lv_obj_set_style_text_font(lblSQ, &lv_font_montserrat_12, 0);
    lv_obj_center(lblSQ);

    m_labelQuadResult = lv_label_create(cardQuad);
    lv_label_set_text(m_labelQuadResult, "Hasil: x1 = 3, x2 = 2");
    lv_obj_set_style_text_font(m_labelQuadResult, &lv_font_montserrat_12, 0);

    // 2. 2x2 System Card
    lv_obj_t* cardLin = lv_obj_create(parent);
    lv_obj_add_style(cardLin, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(cardLin, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(cardLin, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(cardLin, 6, 0);

    lv_obj_t* lblLTitle = lv_label_create(cardLin);
    lv_label_set_text(lblLTitle, "Sistem Persamaan 2 Variabel (ax + by = c)");
    lv_obj_set_style_text_color(lblLTitle, ThemeManager::getInstance().getColorAccentHover(), 0);

    lv_obj_t* rL1 = lv_obj_create(cardLin);
    lv_obj_remove_style_all(rL1);
    lv_obj_set_size(rL1, lv_pct(100), 30);
    lv_obj_set_flex_flow(rL1, LV_FLEX_FLOW_ROW);
    m_taLin2_a1 = lv_textarea_create(rL1); lv_obj_add_style(m_taLin2_a1, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taLin2_a1, lv_pct(30), 28); lv_textarea_set_text(m_taLin2_a1, "2");
    m_taLin2_b1 = lv_textarea_create(rL1); lv_obj_add_style(m_taLin2_b1, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taLin2_b1, lv_pct(30), 28); lv_textarea_set_text(m_taLin2_b1, "1");
    m_taLin2_c1 = lv_textarea_create(rL1); lv_obj_add_style(m_taLin2_c1, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taLin2_c1, lv_pct(30), 28); lv_textarea_set_text(m_taLin2_c1, "8");

    lv_obj_t* rL2 = lv_obj_create(cardLin);
    lv_obj_remove_style_all(rL2);
    lv_obj_set_size(rL2, lv_pct(100), 30);
    lv_obj_set_flex_flow(rL2, LV_FLEX_FLOW_ROW);
    m_taLin2_a2 = lv_textarea_create(rL2); lv_obj_add_style(m_taLin2_a2, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taLin2_a2, lv_pct(30), 28); lv_textarea_set_text(m_taLin2_a2, "1");
    m_taLin2_b2 = lv_textarea_create(rL2); lv_obj_add_style(m_taLin2_b2, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taLin2_b2, lv_pct(30), 28); lv_textarea_set_text(m_taLin2_b2, "-1");
    m_taLin2_c2 = lv_textarea_create(rL2); lv_obj_add_style(m_taLin2_c2, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taLin2_c2, lv_pct(30), 28); lv_textarea_set_text(m_taLin2_c2, "1");

    lv_obj_t* btnSolveLin = lv_button_create(cardLin);
    lv_obj_add_style(btnSolveLin, ThemeManager::getInstance().getBtnAccentStyle(), 0);
    lv_obj_set_size(btnSolveLin, lv_pct(100), 32);
    lv_obj_set_user_data(btnSolveLin, (void*)"solveLin2");
    lv_obj_add_event_cb(btnSolveLin, equationCalcEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lblSL = lv_label_create(btnSolveLin);
    lv_label_set_text(lblSL, "Selesaikan Sistem Persamaan");
    lv_obj_set_style_text_font(lblSL, &lv_font_montserrat_12, 0);
    lv_obj_center(lblSL);

    m_labelLin2Result = lv_label_create(cardLin);
    lv_label_set_text(m_labelLin2Result, "Solusi: x = 3, y = 2");
    lv_obj_set_style_text_font(m_labelLin2Result, &lv_font_montserrat_12, 0);
}

void ScientificView::updateSciDisplay(const std::string& expr, const std::string& val) {
    if (m_labelSciExpr) lv_label_set_text(m_labelSciExpr, expr.c_str());
    if (m_labelSciDisplay) lv_label_set_text(m_labelSciDisplay, val.c_str());
}
