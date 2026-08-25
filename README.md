<div align="center">

  <img src="images/logo.png" alt="XeonCalc Logo" width="128" height="128" />

  # XeonCalc Professional
  **High-Performance Multi-Disciplinary Desktop Scientific Calculator**

  [![Language](https://img.shields.io/badge/Language-C%2B%2B17-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://isocpp.org/)
  [![GUI Engine](https://img.shields.io/badge/GUI-LVGL%20v9-E50914?style=for-the-badge&logo=c&logoColor=white)](https://lvgl.io/)
  [![Platform](https://img.shields.io/badge/Platform-Windows%2010%20%2F%2011-0078D6?style=for-the-badge&logo=windows&logoColor=white)](https://microsoft.com/windows)
  [![Installer](https://img.shields.io/badge/Installer-Inno%20Setup%207-2E7D32?style=for-the-badge)](https://jrsoftware.org/isinfo.php)
  [![Developer](https://img.shields.io/badge/Developer-AlfandoXeon-FF2E4D?style=for-the-badge&logo=github&logoColor=white)](https://alfandoxeon.github.io)

  <p align="center">
    XeonCalc is a modern, high-performance desktop calculation suite engineered in pure <b>C++17 (Object-Oriented & MVC Architecture)</b> and powered by the <b>LVGL v9 Native Windows graphics engine</b>. Built with a responsive, hardware-accelerated dark crimson interface adhering to modern desktop UI design standards.
  </p>

</div>

---

## Table of Contents
1. [Overview](#overview)
2. [Architectural Highlights](#architectural-highlights)
3. [Core Calculation Engines](#core-calculation-engines)
4. [Hardware Keyboard Interface](#hardware-keyboard-interface)
5. [Build and Compilation Guide](#build-and-compilation-guide)
6. [Installer Generation](#installer-generation)
7. [Developer Profile](#developer-profile)
8. [License and Copyright](#license-and-copyright)

---

## Overview

XeonCalc is designed for engineers, researchers, students, and professionals requiring rapid, accurate computation across diverse scientific domains. Unlike web-based or electron-wrapped calculators, XeonCalc compiles directly to native x86_64 machine instructions with zero external runtime dependencies, providing immediate startup latency and minimal memory footprint.

---

## Architectural Highlights

- **Pure C++17 Core Engine**: Implements domain models with strict encapsulation, algorithmic precision, and memory efficiency.
- **Model-View-Controller (MVC) Separation**: Complete decoupling between mathematical logic, presentation layer, and event handling.
- **Native LVGL v9 Graphics Layer**: Directly interfaces with Windows GDI without heavy frameworks, supporting sub-pixel font rendering, dynamic layout resizing, and smooth visual states.
- **Discrete History Modal**: Dedicated overlay dialog for session logs with direct calculation recall capabilities.
- **Physical Keyboard Subclass Hook**: Low-level Win32 window message interception for latency-free typing and global shortcuts.

```mermaid
graph TD
    subgraph View_Layer [View - LVGL v9 GUI Layer]
        MV[MainView - Root Responsive Layout & Sidebar]
        HM[HistoryModal - Dedicated Dialog]
        TM[ThemeManager - Visual Themes & Dynamic Styling]
        SV[StandardView - Keypad & Dual Display]
        SCIV[ScientificView - Tabbed Scientific Suite]
        CV[ChemistryView - Periodic Table & Stoichiometry]
        PV[PhysicsView - Mechanics, Fluids & Electromagnetics]
        GV[GeographyView - Haversine & Geodesics]
        CURV[CurrencyView - Live Forex & Offline Cache]
        SETV[SettingsView - Preferences & System Diagnostics]
    end

    subgraph Controller_Layer [Controller Layer]
        AC[AppController - Event Dispatcher & Keyboard Subclass Hook]
    end

    subgraph Model_Layer [Model - Domain Engines]
        SM[StandardCalcModel - AST / Shunting-Yard Parser]
        SCIM[ScientificModel - Matrix, Vector, Polynomials]
        CHEMM[ChemistryModel - Formula Parser, Gas & pH Laws]
        PHYSM[PhysicsModel - Classical Mechanics & Thermodynamics]
        GEOM[GeographyModel - Great-Circle & Scale Systems]
        CURRM[CurrencyModel - WinINet HTTP API & Fallback Cache]
        SETTM[SettingsModel - Configuration & History Buffer]
    end

    MV --> AC
    AC --> Model_Layer
    Model_Layer --> AC
    AC --> View_Layer
```

---

## Core Calculation Engines

### 1. Standard Arithmetic Engine
- Dual-line visualization supporting running mathematical expressions and high-precision result display.
- Core arithmetic operations (`+`, `-`, `*`, `/`, `%`), square root (`√`), power (`x²`), reciprocal (`1/x`), and negation (`±`).
- Dedicated memory register stack (`MC`, `MR`, `M+`, `M-`, `MS`).
- Integrated calculation history logging.

### 2. Scientific, Matrix and Vector Computation
- **Advanced Mathematics**: Trigonometric and hyperbolic suites with dual inverse operations, natural and base-10 logarithms, exponents (`e^x`, `10^x`), factorials (`n!`), greatest common divisor (GCD), and least common multiple (LCM).
- **Matrix Operations (2x2 and 3x3)**: Addition, subtraction, matrix multiplication, determinant computation ($\det A$), matrix inversion ($A^{-1}$), and transposition ($A^T$).
- **Vector Calculus (2D and 3D)**: Vector addition, scalar multiplication, dot product ($U \cdot V$), cross product ($U \times V$), Euclidean magnitude ($\|U\|$), and angular deviation ($\theta$).
- **Equation Systems**: Real and complex quadratic solvers ($ax^2 + bx + c = 0$), alongside 2-variable and 3-variable linear equation system solvers.

### 3. Chemical and Stoichiometric Analysis
- **Recursive Molecular Formula Parser**: Evaluates nested brackets and crystalline hydrates (e.g., $H_2SO_4$, $Ca(OH)_2$, $CuSO_4 \cdot 5H_2O$) with 118-element periodic table integration and percentage mass composition.
- **Stoichiometry Conversions**: Multi-way conversion across mass ($g$), moles ($mol$), particle counts ($N$), and solution molarity ($M = n/V$).
- **Ideal Gas Law**: Universal equation of state solver ($P \cdot V = n \cdot R \cdot T$) with automated variable resolution.
- **Acid-Base Equilibria (pH/pOH)**: Formulations for strong acids, strong bases, weak acids ($K_a$), and weak bases ($K_b$).

### 4. Physical Sciences Engine
- **Classical Mechanics**: Newton's Second Law ($F = m \cdot a$), mechanical work ($W = F \cdot s \cdot \cos\theta$), kinetic and potential energy, and complete parabolic projectile trajectories.
- **Thermodynamics and Fluids**: Specific heat transfer ($Q = m \cdot c \cdot \Delta T$), hydrostatic pressure ($P = \rho g h$), and hydraulic Pascal systems.
- **Electromagnetics and Circuits**: Ohm's Law ($V = I \cdot R$), electrical power dissipation, series and parallel equivalent resistance, and electrostatic Coulomb force.

### 5. Geodesic and Cartographic Systems
- **Haversine Geodesic Distance**: Calculates great-circle navigation distances across GPS coordinates in kilometers, statute miles, and nautical miles, alongside compass bearing and azimuth.
- **Map Scale Calculations**: Bi-directional resolution of actual distance ($JS$), chart distance ($JP$), and scale ratios ($S$).
- **Coordinate Transformations**: Decimal Degrees (DD) to Degrees Minutes Seconds (DMS) conversion, with solar longitudinal time variance analysis.

### 6. Foreign Exchange (Forex) Converter
- Automated live currency exchange rates synchronized via the native Windows HTTP subsystem (`WinINet`).
- Embedded offline fallback database supporting 17 global currencies (IDR, USD, EUR, GBP, JPY, SGD, AUD, MYR, CNY, SAR, CAD, CHF, HKD, KRW, THB, INR, AED).
- Currency swap toggle and instant rate quotient reporting.

### 7. Application Settings and Configuration
- Four curated visual themes: Dark Red (Default), Dark Obsidian, Dark Wine, and Light Red.
- Trigonometric angle unit modes: Degrees, Radians, Gradians.
- Decimal precision formatting configurable from 2 to 10 significant digits.
- Interactive developer profile diagnostics and external link handlers.

---

## Hardware Keyboard Interface

XeonCalc captures hardware input through a low-level Win32 window message hook, enabling rapid keyboard data entry:

| Input Key / Shortcut | Function |
| :--- | :--- |
| `0` - `9`, `.`, `,` | Input numeric digits and decimal delimiter |
| `+`, `-`, `*`, `/`, `%`, `^` | Input arithmetic and algebraic operators |
| `Enter` or `=` | Execute calculation and evaluate active expression |
| `Backspace` / `Delete` | Remove the most recent character in buffer |
| `Escape` or `C` | Reset and clear current calculation registers |
| `Ctrl + H` | Toggle dedicated Calculation History Modal |
| `Ctrl + M` | Toggle Navigation Sidebar |
| `Ctrl + 1` through `Ctrl + 7` | Instantaneous mode switching across calculation modules |

---

## Build and Compilation Guide

### Prerequisites
- **Toolchain**: MinGW-w64 GCC (version 11.0 or newer recommended) with `g++` and `windres` available in system PATH.
- **Python**: Python 3.8+ (used by the multi-threaded LVGL engine builder).
- **Inno Setup 7** (optional, for standalone installer compilation).

### Compilation Procedure
Execute the automated build script:
```cmd
build.bat
```

To compile and immediately execute the binary:
```cmd
build.bat --run
```

The resulting standalone binary is generated at:
```text
bin/XeonCalc.exe
```

---

## Installer Generation

To build the self-contained Windows setup package:
```cmd
"C:\Program Files\Inno Setup 7\iscc.exe" setup.iss
```

The compiled installer will be located at:
```text
installer/XeonCalc_v1.0.0_Setup.exe
```

---

## Developer Profile

- **Lead Engineer**: Grateo Alfando Atmojo
- **Alias / Handle**: **AlfandoXeon**
- **Discipline**: Informatics Engineering (Specialization: IT Networks & Systems)
- **Technical Competencies**: C / C++, Python, JavaScript (Node.js), PHP, HTML & CSS, Network Engineering & Infrastructure
- **Official Portfolio**: [https://alfandoxeon.github.io](https://alfandoxeon.github.io)
- **Instagram**: [@grteo_alfndd21](https://instagram.com/grteo_alfndd21)
- **WhatsApp**: `+62 857-6417-5824`

---

## License and Copyright

Copyright &copy; 2026 **AlfandoXeon**. All rights reserved.  
Distributed under the terms of the [MIT License](LICENSE).
