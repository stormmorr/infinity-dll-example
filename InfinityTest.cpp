#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <cstdint>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

class InfinityDll
{
    using Initialize = bool (*)();
    using GetError = const char* (*)();
    using Create = void* (*)();
    using Destroy = void (*)(void*);
    using ClearFn = void (*)(void*);
    using PushFn = void (*)(void*, const std::uint8_t*, std::size_t);
    using Launch = void (*)(void*);
    using GetString = int (*)(void*, wchar_t**, std::size_t*);
    using UncompressFn = void (*)(void*, const char*);
    using FreeMemory = void (*)(void*, wchar_t*);

public:
    explicit InfinityDll(const wchar_t* path)
    {
        wchar_t fullPath[32768];
        const DWORD length = GetFullPathNameW(path, DWORD(std::size(fullPath)),
                                              fullPath, nullptr);
        if (length == 0 || length >= std::size(fullPath))
            throw std::runtime_error("Cannot resolve DLL path");

        module_ = LoadLibraryExW(fullPath, nullptr,
                                 LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR |
                                 LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
        if (!module_)
            throw std::runtime_error("Cannot load Infinity.dll (Windows error " +
                                     std::to_string(GetLastError()) + ")");
        try
        {
            initialize_ = Load<Initialize>("InitializeLicense");
            error_ = Load<GetError>("GetLastLicenseError");
            create_ = Load<Create>("Infinity_Create");
            destroy_ = Load<Destroy>("Infinity_Destroy");
            clear_ = Load<ClearFn>("Infinity_Clear_All");
            push_ = Load<PushFn>("Infinity_PushBoolVectorRaw");
            launch_ = Load<Launch>("Infinity_LaunchCompression");
            getChain_ = Load<GetString>("Infinity_GetShareChain");
            uncompress_ = Load<UncompressFn>("Infinity_UncompressShareChain");
            getBools_ = Load<GetString>("Infinity_GetBoolVector");
            freeMemory_ = Load<FreeMemory>("Infinity_FreeMemory");
        }
        catch (...)
        {
            FreeLibrary(module_);
            module_ = nullptr;
            throw;
        }
    }

    InfinityDll(const InfinityDll&) = delete;
    InfinityDll& operator=(const InfinityDll&) = delete;
    ~InfinityDll()
    {
        if (object_) destroy_(object_);
        if (module_) FreeLibrary(module_);
    }

    void InitializeAndCreate()
    {
        if (!initialize_())
        {
            const char* message = error_();
            throw std::runtime_error(message ? message : "License initialization failed");
        }
        object_ = create_();
        if (!object_) throw std::runtime_error("Infinity_Create returned null");
    }

    void Clear() { clear_(object_); }
    void Push(const std::vector<std::uint8_t>& bits)
    {
        push_(object_, bits.data(), bits.size());
    }
    void Compress() { launch_(object_); }
    void Uncompress(const std::string& chain) { uncompress_(object_, chain.c_str()); }

    std::wstring Read(GetString getter)
    {
        wchar_t* buffer = nullptr;
        std::size_t length = 0;
        const int result = getter(object_, &buffer, &length);
        if (result != 0 || !buffer)
            throw std::runtime_error("Infinity string getter failed");
        try
        {
            // The existing InfinityClient expects a NUL-terminated string.
            std::wstring text(buffer);
            freeMemory_(object_, buffer);
            return text;
        }
        catch (...)
        {
            freeMemory_(object_, buffer);
            throw;
        }
    }

    std::string ShareChain()
    {
        const auto text = Read(getChain_);
        std::string chain;
        for (wchar_t ch : text)
        {
            if (ch < 0 || ch > 127)
                throw std::runtime_error("Share chain is not ASCII");
            chain.push_back(static_cast<char>(ch));
        }
        return chain;
    }

    std::vector<std::uint8_t> Bools()
    {
        const auto text = Read(getBools_);
        std::vector<std::uint8_t> bits;
        for (auto it = text.rbegin(); it != text.rend(); ++it)
        {
            if (*it != L'0' && *it != L'1')
                throw std::runtime_error("Infinity returned an invalid bool character");
            bits.push_back(*it == L'1' ? 1 : 0);
        }
        return bits;
    }

private:
    template <typename T> T Load(const char* name)
    {
        auto fn = reinterpret_cast<T>(GetProcAddress(module_, name));
        if (!fn) throw std::runtime_error(std::string("Missing DLL export: ") + name);
        return fn;
    }
    HMODULE module_ = nullptr;
    void* object_ = nullptr;
    Initialize initialize_ = nullptr;
    GetError error_ = nullptr;
    Create create_ = nullptr;
    Destroy destroy_ = nullptr;
    ClearFn clear_ = nullptr;
    PushFn push_ = nullptr;
    Launch launch_ = nullptr;
    GetString getChain_ = nullptr;
    UncompressFn uncompress_ = nullptr;
    GetString getBools_ = nullptr;
    FreeMemory freeMemory_ = nullptr;
};

int wmain(int argc, wchar_t** argv)
{
    try
    {
        if (argc > 2) throw std::runtime_error("Usage: InfinityTest.exe [path-to-Infinity.dll]");
        InfinityDll dll(argc == 2 ? argv[1] : L"bin\\Infinity.dll");
        dll.InitializeAndCreate();
        const std::vector<std::uint8_t> input{1, 0, 1, 0, 1, 0, 1, 0};
        dll.Clear();
        dll.Push(input);
        dll.Compress();
        const std::string chain = dll.ShareChain();
        std::cout << "Share chain: " << chain << '\n';
        dll.Uncompress(chain);
        const auto output = dll.Bools();
        std::cout << "Received: ";
        for (auto bit : output) std::cout << unsigned(bit);
        std::cout << '\n';
        if (output != input) throw std::runtime_error("Round trip mismatch");
        std::cout << "Round trip OK\n";
        return 0;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
