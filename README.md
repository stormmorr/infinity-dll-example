# Infinity DLL example

Example of how to use Infinity Dll.

Windows x64 C++17 console example that dynamically loads `Infinity.dll`,
initializes its license, sends eight bools, retrieves the share chain, and
checks the recovered bools. The DLL remains responsible for its own server,
network and license configuration. This example does not bypass licensing.

## Files and setup

The DLL is not included. Place the version you are authorized to distribute in
`bin\Infinity.dll`, along with its redistributable runtime DLL dependencies.
Keep credentials, tokens, `developer.mix`, licenses and other private data out
of this public repository. Refer to your DLL's licensing instructions for
files and server settings needed at runtime.

From the **x64 Native Tools Command Prompt for Visual Studio 2022**, in the
repository directory:

```bat
cl /std:c++17 /EHsc /W4 /MD InfinityTest.cpp /Fe:InfinityTest.exe
InfinityTest.exe
```

By default the DLL path is `bin\Infinity.dll` relative to the current working
directory. Alternatively, pass a path explicitly:

```bat
InfinityTest.exe "C:\path\to\Infinity.dll"
```

The executable and DLL must have the same architecture. The example uses the
DLL directory and standard Windows DLL search directories for dependencies;
license files may be relative to the working directory depending on the DLL.

## ABI assumptions

This example matches the previously supplied `InfinityClient` interface,
including `bool InitializeLicense()` and `void Infinity_Destroy(void*)`. It
expects the getters to return NUL-terminated `wchar_t` strings freed through
`Infinity_FreeMemory`, an ASCII share chain, and bool characters in reverse
order. Verify these assumptions against the exact DLL build and export
declarations before distribution. Use `dumpbin /exports bin\Infinity.dll` to
inspect export names. If the DLL reports an error, the program prints it and
returns a nonzero exit code.

The example executable and DLL have not been tested together here. LinkMesh V7
stores records externally; a smaller share chain alone does not demonstrate
compression when the store and network data are counted.
