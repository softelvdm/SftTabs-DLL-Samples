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
| DemoSample | [C/DemoSample](C/DemoSample) | [MFC/DemoSample](MFC/DemoSample) | A tab control with text, pictures and colors on its tabs, with options for its style, rows, pictures, buttons, dark mode and high contrast |
| EventViewer | [C/EventViewer](C/EventViewer) | [MFC/EventViewer](MFC/EventViewer) | The notifications of a tab control and their data, with drag and drop, close buttons, a disabled tab and a page that refuses to be left |
| Settings | [C/Settings](C/Settings) | [MFC/Settings](MFC/Settings) | A tabbed dialog that checks what was entered, with an Apply button and a second tab control on one of its pages |
| TextEditor | [C/TextEditor](C/TextEditor) | [MFC/TextEditor](MFC/TextEditor) | A tab for each open document, with close buttons, tooltips and reordering. The C sample drags tabs from window to window, the MFC sample is an MDI application |
| Wizard | — | [MFC/Wizard](MFC/Wizard) | A wizard with Back, Next and Finish buttons, a list of the steps and a page that can be skipped |
| ServerMonitor | — | [MFC/ServerMonitor](MFC/ServerMonitor) | Owner-drawn tabs on the left side of an MFC view, with windows as pages and values that change all the time |

All samples follow the Windows dark mode and high contrast settings and the scaling of the monitor they are on, and all of them can be used with the keyboard alone.

The documentation's [Samples](https://softelvdm.com/Documentation/SftTabs%20DLL%207%200/Topic/g_samples) topic has a page for each sample.

## Building the samples

1. Install SftTabs/DLL from the [product page](https://softelvdm.com/Store/Product-Detail/Name/SftTabs%20DLL%207%200?ProductId=3126). The free trial works. Setup installs the product in `C:\Program Files (x86)\Softelvdm\SftTabs DLL 7.0`, where the sample projects find its `Include` and `Lib` folders, and installs the DLLs in the Windows system folder, so the samples run as built.
2. Open a sample's `.sln` file in Visual Studio 2022 or later and run it. Each project builds 32-bit (Win32) and 64-bit (x64) applications.

If the product is installed in another folder, set the `SftTabsDLLDir` environment variable to that folder, or change the default in `Directory.Build.props`.

## AI coding assistants

GitHub Copilot, Claude Code and other assistants that support remote MCP servers can search and read the SftTabs/DLL documentation through `https://softelvdm.com/mcp` after you sign in once with a softelvdm.com account. The documentation is also published as [llms.txt](https://softelvdm.com/llms.txt).

## License

The sample code in this repository is available under the [MIT License](LICENSE), so you can copy it into your own applications. SftTabs/DLL itself is commercial software, licensed under the [Softel vdm License Agreement](https://softelvdm.com/Purchase/License%20Agreement).
