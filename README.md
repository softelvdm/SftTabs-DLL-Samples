# SftTabs/DLL Samples

C and C++/MFC sample projects for **SftTabs/DLL 7.0**, a Win32 tab control with one or more rows of tabs in many styles, for applications written in C, C++ and MFC.

![SftTabs/DLL tab controls: property sheet tabs, button tabs, two rows of colored tabs, document tabs with scroll and close buttons, vertical tabs on the left and tabs on two sides](images/sfttabs-dll.png)

**[Product page and free trial](https://softelvdm.com/Store/Product-Detail/Name/SftTabs%20DLL%207%200?ProductId=3126)** · **[Documentation](https://softelvdm.com/Documentation/SftTabs%20DLL%207%200)**

## What SftTabs/DLL does

- One or more rows of tabs (up to 32 rows and 256 tabs), with automatic multi-row layout, scrollable tabs and fixed or variable tab widths
- 75 customizable tab styles, tabs in different colors, solid or gradient-filled, that can change with the tab's state, and owner-drawn tabs and background
- Images on each tab for normal, hot and disabled tabs: bitmaps, icons, image lists, GDI+ images, check boxes and radio buttons
- Hidden and disabled tabs, single or multi-line labels with keyboard mnemonics, tooltips, flyby highlighting and an optional close button on each tab
- Tabbed dialogs, tabbed windows and wizard-style dialogs, with transition effects, tab reordering and drag and drop
- The SftTabs/DLL Wizard designs and tests a tab control without programming and generates the C or C++/MFC code for it
- Dark mode through `SftTabs_SetDarkMode` (`SFTTABS_DARKMODE_AUTO`, the default, follows the Windows light/dark setting), Windows High Contrast, Per-Monitor v2 DPI, and UI Automation for screen readers
- C and C++ with Visual Studio, with the MFC classes for tab controls, tabbed dialogs and tabbed windows supplied as source code, for 64-bit, 32-bit and ARM64 applications on Windows 10 and later
- Applications you build with SftTabs/DLL ship royalty-free, with only the DLL redistributed

## Samples

| Sample | C | MFC | Shows |
| --- | --- | --- | --- |
| Dialog | [C/Dialog](C/Dialog) | [MFC/Dialog](MFC/Dialog) | A tabbed dialog with nested tabs, graphics and transition effects |
| Features 1 | — | [MFC/Features 1](MFC/Features%201) | A background bitmap outside the tab control and owner-drawn tabs |
| Images | [C/Images](C/Images) | [MFC/Images](MFC/Images) | GDI+ images, bitmaps, icons, check boxes and image handling |
| MDI | — | [MFC/MDI](MFC/MDI) | An MDI application with a tab control that selects the active document |
| SDI | — | [MFC/SDI](MFC/SDI) | An SDI application with a tab control on its document view |
| Window | [C/Window](C/Window) | — | A tabbed window |
| Wizard 1 | — | [MFC/Wizard 1](MFC/Wizard%201) | A tabbed dialog with a wizard-style tab control |
| Wizard 2 | — | [MFC/Wizard 2](MFC/Wizard%202) | Another tabbed dialog with a wizard-style tab control |

The documentation's [Samples](https://softelvdm.com/Documentation/SftTabs%20DLL%207%200/Topic/g_samples) topic has a page for each sample.

## Building the samples

1. Install SftTabs/DLL from the [product page](https://softelvdm.com/Store/Product-Detail/Name/SftTabs%20DLL%207%200?ProductId=3126); the free trial works. Setup installs the product in `C:\Program Files (x86)\Softelvdm\SftTabs DLL 7.0`, where the sample projects find its `Include` and `Lib` folders, and installs the DLLs in the Windows system folder, so the samples run as built.
2. Open a sample's `.sln` file in Visual Studio 2022 or later and run it. Each project builds 32-bit (Win32) and 64-bit (x64) applications.

If the product is installed in another folder, set the `SftTabsDLLDir` environment variable to that folder, or change the default in `Directory.Build.props`.

## AI coding assistants

GitHub Copilot, Claude Code and other assistants that support remote MCP servers can search and read the SftTabs/DLL documentation through `https://softelvdm.com/mcp` after you sign in once with a softelvdm.com account. The documentation is also published as [llms.txt](https://softelvdm.com/llms.txt).

## License

The sample code in this repository is available under the [MIT License](LICENSE), so you can copy it into your own applications. SftTabs/DLL itself is commercial software, licensed under the [Softel vdm License Agreement](https://softelvdm.com/Purchase/License%20Agreement).
