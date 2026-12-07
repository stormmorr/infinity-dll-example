# Infinity DLL example

Example of how to use Infinity Dll.

Windows x64 C++17 console example that initializes `Infinity.dll`'s license,
creates an `InfinityClient`, sends eight bools, retrieves the share chain, and
checks the recovered bools. The DLL remains responsible for its own server,
network and license configuration. This example does not bypass licensing.

## Files and setup

The supplied DLL is in `bin\Infinity.dll`. Put any required redistributable
runtime DLL dependencies alongside it.
Keep credentials, tokens, `developer.mix`, licenses and other private data out
of this public repository. Refer to your DLL's licensing instructions for
files and server settings needed at runtime.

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
