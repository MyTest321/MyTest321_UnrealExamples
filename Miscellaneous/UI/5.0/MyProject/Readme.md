# MyProject
- UMG in practice

## Requirements
- Unreal Editor 5.0.3
- Visual Studio 2022
- MSVC v143 - VS 2022 C++ x64/x86 build tool (v14.38-17.8) (Out of support)
- .NET Core 3.1 Runtime (Out of support)

### Maybe manually select MSVC version for UnrealBuildTool(UBT)
***UBT may not happy when you have multi MSVC version in VS2022, cuz it default use higher version to compile.***

- Open **%APPDATA%/Unreal Engine/UnrealBuildTool/BuildConfiguration.xml** and modify kind of
```xml
<?xml version="1.0" encoding="utf-8"?>
<Configuration xmlns="https://www.unrealengine.com/BuildConfiguration">
    <WindowsPlatform>
        <!-- Please Replace Your MSVC version !! -->
        <!-- Check Your MSVC version: "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC" !!-->
        <CompilerVersion>14.38.33130</CompilerVersion>
    </WindowsPlatform>
</Configuration>
```

## How to Build
- Run `gen_vs2022.bat`
- Open `MyProject.sln` and Compile/Run

## Screenshots

![](./screenshots/Snipaste_2026-12-10_10-17-35_StartupModalWidget.png)
![](./screenshots/Snipaste_2026-12-10_10-18-36_MyShopWidget.png)


-------------------------------------------------------------------------------
***My pattern for manupliate UX, UI and game business logic***

1. First make a UX Layout
- For hierarchy: **Canvas/Overlay/Grid**
- For list container: **WrapBox/ScrollBox**
- For layout: **Spacer/SizeBox/HorizontalBox/VerticalBox**
![](./screenshots/Snipaste_2026-12-10_10-22-23_UX.png)

2. UI(Designer) using UX Layout by **NameSlot**
![](./screenshots/Snipaste_2026-12-10_10-22-23_UX_BlueprintGraph.png)

3. UI(Blueprint) base on a custom C++ class(Logic Only), driven by **BlueprintImplementableEvent** / **BlueprintCallable**
![](./screenshots/Snipaste_2026-12-10_10-22-23_UX_BlueprintGraph.png)
And using **Event Pre Construct** to preview test, driven by **DataTable**
![](./screenshots/Snipaste_2026-12-10_10-22-23_PreviewByPreConstruct.png)

4. Testing in WBP
![](./screenshots/Snipaste_2026-12-10_10-22-23_Preview.png)
Or Testing in PIE with **Widget Reflector**
![](./screenshots/Snipaste_2026-12-10_11-23-14_WidgetReflector.png)


-------------------------------------------------------------------------------
## References
- https://www.unrealengine.com/tech-blog/umg-best-practices?lang=en-US
- https://unreal-garden.com/tutorials/ui-bindwidget/
- https://flassari.notion.site/UE-Tips-Best-Practices-3ff4c3297b414a66886c969ff741c5ba#addf0e2b32834f7792396631f551bd46
