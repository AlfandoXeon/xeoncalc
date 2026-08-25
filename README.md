<div align="center">

  <img src="images/logo.png" alt="XeonCalc Logo" width="128" height="128" />

  # ⚡ XeonCalc Professional
  **High-Performance Multi-Disciplinary Desktop Scientific Calculator**

  [![Language](https://img.shields.io/badge/Language-C%2B%2B17-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://isocpp.org/)
  [![GUI Engine](https://img.shields.io/badge/GUI-LVGL%20v9-E50914?style=for-the-badge&logo=c&logoColor=white)](https://lvgl.io/)
  [![Platform](https://img.shields.io/badge/Platform-Windows%2010%20%2F%2011-0078D6?style=for-the-badge&logo=windows&logoColor=white)](https://microsoft.com/windows)
  [![Installer](https://img.shields.io/badge/Installer-Inno%20Setup%207-2E7D32?style=for-the-badge)](https://jrsoftware.org/isinfo.php)
  [![Developer](https://img.shields.io/badge/Developer-AlfandoXeon-FF2E4D?style=for-the-badge&logo=github&logoColor=white)](https://alfandoxeon.github.io)

  <p align="center">
    <b>XeonCalc</b> adalah aplikasi kalkulator desktop modern berkinerja tinggi yang dibangun dengan arsitektur <b>C++ OOP & MVC Murni</b> bertenaga engine grafis <b>LVGL v9 (Native Windows Driver)</b>. Dirancang dengan estetika modern <i>Dark Crimson Neon</i> yang responsif ala Windows 11 Fluent Design.
  </p>

</div>

---

## 📑 Daftar Isi
1. [Fitur Utama](#-fitur-utama)
2. [Arsitektur Sistem (MVC & OOP)](#-arsitektur-sistem-mvc--oop)
3. [Rincian 6 Modul Perhitungan](#-rincian-6-modul-perhitungan)
4. [Dukungan Keyboard Fisik](#-dukungan-keyboard-fisik)
5. [Tangkapan Layar & Desain](#-tangkapan-layar--desain)
6. [Panduan Build & Kompilasi](#-panduan-build--kompilasi)
7. [Pembuatan Installer Standalone](#-pembuatan-installer-standalone)
8. [Profil Pengembang](#-profil-pengembang)
9. [Lisensi & Hak Cipta](#-lisensi--hak-cipta)

---

## 🌟 Fitur Utama

- 🎨 **Modern Dark-Red Neon UI**: Antarmuka responsif dan estetik bertenaga LVGL v9 dengan efek *hover glow*, bayangan dinamis, dan 4 pilihan tema visual.
- 🏛️ **Arsitektur C++ Murni (OOP & MVC)**: Pemisahan tegas antara logika matematika (*Model*), antarmuka grafis (*View*), dan orkestrasi aplikasi (*Controller*).
- 🗂️ **Modal Riwayat Perhitungan Terpisah**: Riwayat kalkulasi dengan dialog modal elegan, detail waktu, tag kategori, serta fitur **"Gunakan / Restore"** instan.
- ⌨️ **Dukungan Penuh Keyboard Fisik**: Mengetik angka, operator, hapus karakter (*Backspace*), eksekusi (*Enter*), serta shortcut `Ctrl+H`, `Ctrl+M`, `Ctrl+1..7`.
- ⚡ **Ultra Ringan & Portabel**: Berjalan lancar tanpa runtime eksternal yang berat, ukuran executable hanya **~2 MB**.
- 📦 **Installer Inno Setup 7 Profesional**: Dilengkapi installer mandiri dengan kompresi LZMA2 Ultra.

---

## 🏛️ Arsitektur Sistem (MVC & OOP)

```mermaid
graph TD
    subgraph View_Layer [View - GUI LVGL v9]
        MV[MainView - Header, Responsive Container, Drawer]
        HM[HistoryModal - Dedicated Dialog]
        TM[ThemeManager - DarkRed / Obsidian / Wine / Light]
        SV[StandardView]
        SCIV[ScientificView - Tabview 4-in-1]
        CV[ChemistryView - Tabview 4-in-1]
        PV[PhysicsView - Tabview 3-in-1]
        GV[GeographyView - Tabview 3-in-1]
        CURV[CurrencyView - Live API Converter]
        SETV[SettingsView - Preferences & Dev Info]
    end

    subgraph Controller_Layer [Controller]
        AC[AppController - Event Dispatcher & Keyboard Subclass Hook]
    end

    subgraph Model_Layer [Model - Domain Engines]
        SM[StandardCalcModel - AST / Shunting-Yard Parser]
        SCIM[ScientificModel - Matrix, Vector, Quadratic]
        CHEMM[ChemistryModel - Formula Parser, Stoik, pH]
        PHYSM[PhysicsModel - Mechanics, Thermo, Ohm]
        GEOM[GeographyModel - Haversine, Map Scale]
        CURRM[CurrencyModel - WinINet HTTP API & Offline Cache]
        SETTM[SettingsModel - Theme, Precision, Angle Units]
    end

    MV --> AC
    AC --> Model_Layer
    Model_Layer --> AC
    AC --> View_Layer
```

---

## 🔬 Rincian 6 Modul Perhitungan

### 1. 🧮 Kalkulator Standar
- Layar tampilan ganda (ekspresi berjalan + hasil kalkulasi besar).
- Operasi dasar (`+`, `-`, `*`, `/`, `%`), akar kuadrat (`√`), kuadrat (`x²`), resiprokal (`1/x`), plus/minus (`±`).
- Register memori lengkap: `MC`, `MR`, `M+`, `M-`, `MS`.
- Riwayat kalkulasi otomatis.

### 2. 📐 Kalkulator Ilmiah, Matriks & Vektor
- **Sains Lanjutan**: Trigonometri (`sin`, `cos`, `tan`, `asin`, `acos`, `atan`, `sinh`, `cosh`, `tanh`), logaritma (`ln`, `log10`), eksponensial (`e^x`, `10^x`), faktorial (`n!`), FPB/KPK ($GCD$/$LCM$), serta konstanta ($\pi, e$).
- **Matriks 2x2 & 3x3**: Penjumlahan, Pengurangan, Perkalian ($A \times B$), Determinan ($\det(A)$), Invers ($A^{-1}$), dan Transpose ($A^T$).
- **Vektor 2D & 3D**: Penjumlahan, Pengurangan, Perkalian Titik (Dot Product $U \cdot V$), Perkalian Silang (Cross Product $U \times V$), Panjang Vektor ($\|U\|$), dan Sudut antara vektor ($\theta$).
- **Penyelesai Persamaan (Equation Solver)**: Persamaan kuadrat ($ax^2 + bx + c = 0$) dengan akar riil maupun imajiner, serta Sistem Persamaan Linier 2 variabel.

### 3. 🧪 Kalkulator Kimia
- **Parser Formula & Massa Molar ($M_r$)**: Mendukung tanda kurung bersarang dan hidrat (e.g. `H2SO4`, `Ca(OH)2`, `CuSO4.5H2O`) lengkap dengan tabel periodik 118 unsur dan persentase massa unsur.
- **Stoikiometri & Mol**: Konversi Massa ($g$) $\leftrightarrow$ Mol ($mol$) $\leftrightarrow$ Partikel ($N$) dan Molaritas larutan ($M = n/V$).
- **Hukum Gas Ideal**: $P \cdot V = n \cdot R \cdot T$ (mencari variabel $P$, $V$, $n$, atau $T$).
- **Kalkulator pH & pOH**: Asam Kuat, Basa Kuat, Asam Lemah ($K_a$), dan Basa Lemah ($K_b$).

### 4. ⚙️ Kalkulator Fisika
- **Mekanika & Gaya**: Hukum Newton II ($F = m \cdot a$), Usaha ($W = F \cdot s \cdot \cos\theta$), Energi Kinetik & Potensial, dan Gerak Parabola ($X_{max}, H_{max}, t_{flight}$).
- **Termodinamika & Fluida**: Kalor ($Q = m \cdot c \cdot \Delta T$), Tekanan Hidrostatis ($P_h = \rho g h$), dan Hukum Pascal ($F_2 = F_1 \cdot \frac{A_2}{A_1}$).
- **Kelistrikan**: Hukum Ohm ($V = I \cdot R$), Daya Listrik ($P = V \cdot I$), Hambatan Seri & Paralel, dan Hukum Coulomb ($F = k \cdot \frac{|q_1 q_2|}{r^2}$).

### 5. 🌍 Kalkulator Geografi
- **Jarak Haversine (Great-Circle)**: Menghitung jarak geodesic akurat antara 2 koordinat GPS (dalam Kilometer, Mil, dan Mil Laut) beserta Azimuth / Arah Mata Angin.
- **Skala Peta**: Menghitung Jarak Sebenarnya (JS), Jarak Peta (JP), atau Rasio Skala ($S$).
- **Konversi Koordinat**: Desimal (DD) $\leftrightarrow$ Derajat Menit Detik (DMS) & Estimasi Waktu Berdasarkan Garis Bujur.

### 6. 💱 Kalkulator Mata Uang
- Integrasi live exchange API via Windows `WinINet`.
- Nilai tukar offline fallback terintegrasi untuk 17 mata uang utama (IDR, USD, EUR, GBP, JPY, SGD, AUD, MYR, CNY, SAR, CAD, CHF, HKD, KRW, THB, INR, AED).
- Fitur Swap cepat mata uang.

### 7. ⚙️ Pengaturan & Personalisasi
- Pilihan 4 Tema: **Dark Red (Default)**, **Dark Obsidian**, **Dark Wine**, dan **Light Red**.
- Unit sudut: **Degrees**, **Radians**, **Gradians**.
- Presisi desimal (2 s.d. 10 digit).
- Profil pengembang interaktif dengan tombol menuju portofolio resmi.

---

## ⌨️ Dukungan Keyboard Fisik

| Tombol / Pintasan | Fungsi |
| :--- | :--- |
| `0` - `9`, `.`, `,` | Memasukkan angka & titik desimal |
| `+`, `-`, `*`, `/`, `%`, `^` | Memasukkan operator matematika |
| `Enter` atau `=` | Menghitung hasil kalkulasi saat ini |
| `Backspace` / `Delete` | Menghapus 1 karakter terakhir |
| `Escape` atau `C` | Membersihkan layar kalkulator (*Clear*) |
| `Ctrl + H` | Membuka / Menutup Modal Riwayat Perhitungan |
| `Ctrl + M` | Membuka / Menutup Menu Sidebar Navigasi |
| `Ctrl + 1` s.d. `Ctrl + 7` | Berpindah antar mode kalkulator secara instan |

---

## 🛠️ Panduan Build & Kompilasi

### Prasyarat
- **Compiler**: MinGW-w64 GCC (disarankan versi 11+) dengan g++ pada PATH.
- **Python**: Python 3.8+ (digunakan untuk kompilasi multi-threaded library LVGL).
- **Inno Setup 7** (opsional, untuk membuat file setup installer).

### Langkah Kompilasi
Cukup jalankan script batch otomatis:
```cmd
build.bat
```
Untuk mengompilasi dan langsung menjalankan aplikasi:
```cmd
build.bat --run
```

Executable output akan dihasilkan pada folder:
```text
bin/XeonCalc.exe
```

---

## 📦 Pembuatan Installer Standalone

Untuk mengompilasi installer setup profesional Windows:
```cmd
"C:\Program Files\Inno Setup 7\iscc.exe" setup.iss
```
File installer siap rilis akan tersimpan pada:
```text
installer/XeonCalc_v1.0.0_Setup.exe
```

---

## 👨‍💻 Profil Pengembang

Aplikasi ini dirancang dan dikembangkan oleh:

- **Nama**: Grateo Alfando Atmojo (Tyo)
- **Alias / Brand**: **AlfandoXeon**
- **Program Studi**: Teknik Informatika (IT Network)
- **Keahlian**: C / C++, Python, JavaScript (Node.js), PHP, HTML & CSS, IT Networking & Infrastructure
- **Portofolio Resmi**: [https://alfandoxeon.github.io](https://alfandoxeon.github.io)
- **Instagram**: [@grteo_alfndd21](https://instagram.com/grteo_alfndd21)
- **WhatsApp**: `085764175824`

---

## 📄 Lisensi & Hak Cipta

Hak Cipta &copy; 2026 **AlfandoXeon**. Seluruh hak cipta dilindungi undang-undang.
Dilisensikan di bawah [MIT License](LICENSE).
