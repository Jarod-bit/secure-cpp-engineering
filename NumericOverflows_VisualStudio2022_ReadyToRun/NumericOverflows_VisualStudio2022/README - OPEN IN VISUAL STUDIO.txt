VISUAL STUDIO 2022 - OPEN AND RUN

1. Right-click the ZIP and choose Extract All... (do not run from inside ZIP).
2. Open the extracted NumericOverflows_VisualStudio2022 folder.
3. Double-click NumericOverflows.sln to launch Visual Studio 2022.
4. If prompted to retarget the Windows SDK, accept. If prompted to install components, use Visual Studio Installer to add 'Desktop development with C++' (includes MSVC and Windows SDK).
5. On the toolbar, choose Debug and x64.
6. Build > Build Solution (or Ctrl+Shift+B).
7. Debug > Start Without Debugging (or Ctrl+F5).
8. For screenshots, use Windows+Shift+S and scroll the console to capture all outputs.

Troubleshooting:
- 'MSB8020 v143 build tools cannot be found': Install Desktop development with C++ in Visual Studio Installer.
- 'Windows SDK version 10.0 was not found': Install the Windows 10 or 11 SDK, or retarget the solution to an installed SDK.
- 'Cannot open include file NumericFunctions.h': Ensure both files remain in the NumericOverflows project subfolder.
- A build error: View > Error List, copy the first error, and share it for debugging.

This solution was generated for Visual Studio 2022 and source-compiled/tested using g++ (C++17). It was not executed in Windows Visual Studio in this environment.
