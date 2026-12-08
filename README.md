# Infinity DLL example

Example of how to use Infinity Dll.

The desktop example is a Windows x64 C++17 console program that initializes `Infinity.dll`'s license,
creates an `InfinityClient`, sends eight bools, retrieves the share chain, and
checks the recovered bools. The DLL remains responsible for its own server,
network and license configuration. This example does not bypass licensing.

There is also a separate C++/WinRT UWP test app for Win32, x64, and ARM64;
see [UWP test app](#uwp-test-app).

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

## UWP test app

`uwp\InfinityUwpTest.sln` is a complete C++/WinRT UWP test-app project, separate
from the desktop console solution. Its page initializes the UWP DLL license,
creates an `InfinityClient`, sends eight bools, and verifies that the recovered
bools match. The UWP headers are in `uwp\include\`: `InfinityAPI.h`,
`InfinityClient.h`, and `InfinityGlobal.h`. The UWP project uses this folder as
an include directory. Its `InfinityClient.h` loads the packaged DLL with
`LoadPackagedLibrary(L"InfinityDll.dll", 0)`; the desktop headers remain
separately in `include\`, where `InfinityClient.h` loads the desktop DLL.

Put each UWP DLL and any architecture-matched runtime DLL dependencies in the
corresponding folder:

```text
uwp\bin\Win32\InfinityDll.dll   # Win32 / x86
uwp\bin\Win32\libcrypto-3.dll
uwp\bin\x64\InfinityDll.dll
uwp\bin\x64\libcrypto-3-x64.dll
uwp\bin\ARM64\InfinityDll.dll
uwp\bin\ARM64\libcrypto-3-arm64.dll
```

The project automatically packages `.dll` files from the folder matching the
selected Visual Studio platform. For example, a **Win32** build includes files
from `uwp\bin\Win32`; x64 and ARM64 builds use their matching folders. In Solution
Explorer, the selected platform's `InfinityDll.dll` appears under the **bin**
filter as content. The existing `bin\Infinity.dll` is the desktop DLL, not the
UWP DLL. Never commit license files or credentials with the binaries.

### Build and run

1. In Visual Studio 2022, install **Universal Windows Platform development**,
   C++/WinRT tools, the Windows 10/11 SDK, and the C++ build tools for the
   architectures you want to test.
2. Open `uwp\InfinityUwpTest.sln`. Right-click the solution and choose **Restore
   NuGet Packages** to install `Microsoft.Windows.CppWinRT` 2.0.250303.1. In the
   toolbar, select **Debug** and one of
   **Win32**, **x64**, or **ARM64**. The matching `InfinityDll.dll` is in that
   platform's `uwp\bin` folder above; add any required runtime DLLs alongside it.
3. Build and deploy with **F5**. If Visual Studio asks for a package signing
   certificate, create a local test certificate whose publisher matches
   `CN=Infinity UWP Test` in `Package.appxmanifest`. The sample manifest grants
   `internetClient` for license/network access.
4. Click **Run bool round trip**. The page shows success or failure; Visual
   Studio's **Output → Debug** window shows the input, share chain, recovered
   bools and detailed errors.

The project loads the DLL at runtime. `InfinityDll.dll` and every native
dependency must match the selected architecture and be packaged at the app's
package root.

The sample loads `InfinityDll.dll` dynamically; that DLL in turn imports its
platform's `libcrypto` DLL. The application does not directly link a crypto
`.lib`, and adding one to the application would not remove the DLL's runtime
dependency. The included OpenSSL DLLs must match the Infinity DLL's architecture
and required exports. Verify UWP compatibility and test each packaged build
before distribution.

The sample calls `InitializeLicense()` without arguments, as confirmed for the
UWP DLL. It does not create or pass a license file path; configure any license
files and network access according to your DLL's actual requirements. UWP
`ApplicationData::Current().LocalFolder()` is writable, whereas the installed
package is not. Do not assume the DLL reads a file from LocalFolder unless its
implementation says so. The example runs synchronously on the UI thread;
long-running network or compression work should be moved off the UI thread in a
production app. Debug output may contain a share chain; don't publish sensitive
output.

The UWP app and its project files have not been compiled or run with MSVC here.
Test the packaged app on Windows for each architecture, including the actual
DLL, dependencies and licensing. This is a development test app, not a
Store-ready release package.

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
