# Infinity DLL example

Example of how to use Infinity Dll.

The desktop example is a Windows x64 C++17 console program that initializes `Infinity.dll`'s license,
creates an `InfinityClient`, sends eight bools, retrieves the share chain, and
checks the recovered bools. The DLL remains responsible for its own server,
network and license configuration. This example does not bypass licensing.

There is also a separate C++/WinRT UWP page example for Win32, x64, and ARM64.
The UWP binaries are not included yet; see [UWP example](#uwp-example).

## Desktop example

The supplied DLL is in `bin\Infinity.dll`. Put any required redistributable
runtime DLL dependencies alongside it.
Keep credentials, tokens, `developer.mix`, licenses and other private data out
of this public repository. Refer to your DLL's licensing instructions for
files and server settings needed at runtime.

### Visual Studio 2022

Install the **Desktop development with C++** workload and a Windows 10 or 11
SDK with C++/WinRT headers. Open `InfinityExample.vcxproj`, select **x64** and
**Debug** or **Release**, then choose **Build**. The project copies DLLs from
`bin` to `bin\x64\Debug` or `bin\x64\Release` next to `InfinityTest.exe`.
Start without debugging with **Ctrl+F5**, or debug with **F5**. The debugger's
working directory is the repository root, where the DLL may expect its license
files; consult the DLL's licensing instructions for the required files.

The project uses the release dynamic C++ runtime (`/MD`) for both
configurations, matching the previously described DLL build. Building and
running require an x64 DLL and compatible runtime dependencies; a successful
build alone does not validate licensing or server access.

### Command line

From the **x64 Native Tools Command Prompt for Visual Studio 2022**, in the
repository directory:

```bat
cl /std:c++17 /EHsc /W4 /MD InfinityTest.cpp /Fe:bin\InfinityTest.exe
bin\InfinityTest.exe
```

The executable and DLL must have the same architecture. The executable is built
in `bin` so that Windows can find `Infinity.dll` beside it. The DLL's license
files may be relative to the working directory; the commands above run from the
repository directory.

## UWP example

`uwp\MainPage.cpp` is a page example based on the `Quantum_Angel` C++/WinRT
project; it is **not** a complete UWP project or a replacement for the desktop
console example. `uwp\InfinityClient.h` is the UWP variant of the client and
uses `LoadPackagedLibrary(L"InfinityDll.dll", 0)`. Keep it separate from
`include\InfinityClient.h`, which loads the desktop DLL.

Put each UWP DLL and any architecture-matched runtime DLL dependencies in the
corresponding folder:

```text
uwp\bin\Win32\InfinityDll.dll   # Win32 / x86
uwp\bin\x64\InfinityDll.dll
uwp\bin\ARM64\InfinityDll.dll
```

These are placeholders: **no UWP binaries are provided in this repository yet**.
The existing `bin\Infinity.dll` is the desktop DLL, not the UWP DLL. Never commit
license files or credentials with the binaries.

### Using the page in a UWP app

1. Install Visual Studio's **Universal Windows Platform development** workload
   with C++/WinRT tools, the Windows SDK, and the C++ tools for the target
   architectures. Open or create a C++/WinRT UWP XAML app. Select C++17 in
   **Project Properties → C/C++ → Language → C++ Language Standard** for each
   configuration.
2. Copy the contents of `uwp\MainPage.cpp` into your app's `MainPage.cpp`, and
   adapt it to your app's generated namespace, `MainPage.h`, XAML button and
   handler declarations. If your page does not declare
   `MyProperty`, remove those two example methods. Keep your project's `pch.h`.
   Add the repository's `uwp` and `include` folders, in that order, to
   **C/C++ → General → Additional Include Directories**, so the UWP client and
   shared `InfinityAPI.h` are found.
3. Select the app's target platform, then add that platform's `InfinityDll.dll`
   and its required runtime DLLs to the UWP project as existing files. Set
   **Content** to `Yes` and **Copy to Output Directory** to `Copy if newer` in
   each DLL's properties. Ensure they are packaged at the app package root,
   alongside the app executable, not just present in the repository. When changing
   platform, replace the project entries with the matching DLLs; the folders
   above do not automatically select or package binaries.
4. Build and deploy the app. Click the button and open Visual Studio's
   **Output → Debug** window to see the input, share chain and recovered bits.
   The button reports success only if the round trip matches.

The sample calls `InitializeLicense()` without arguments, as confirmed for the
UWP DLL. It does not create or pass a license file path; configure any license
files and network access according to your DLL's actual requirements. UWP
`ApplicationData::Current().LocalFolder()` is writable, whereas the installed
package is not. Do not assume the DLL reads a file from LocalFolder unless its
implementation says so. The example runs synchronously on the UI thread;
long-running network or compression work should be moved off the UI thread in a
production app. Debug output may contain a share chain; don't publish sensitive
output.

These UWP binaries, their dependencies and the sample have not been tested
together here. Test the packaged app for each architecture, including licensing,
and run the Windows App Certification Kit before Store distribution.

## ABI assumptions

This example uses `include\InfinityClient.h` and `include\InfinityAPI.h`,
including `bool InitializeLicense()` and `void Infinity_Destroy(void*)`. The
client expects NUL-terminated `wchar_t` strings freed through
`Infinity_FreeMemory` and converts returned bool characters in their given order.
Verify these assumptions against the exact DLL build and export
declarations before distribution. Use `dumpbin /exports bin\Infinity.dll` to
inspect export names. If the DLL reports an error, the program prints it and
returns a nonzero exit code.

The example executable and DLL have not been tested together here. LinkMesh V7
stores records externally; a smaller share chain alone does not demonstrate
compression when the store and network data are counted.
