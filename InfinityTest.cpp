//OSIREM ositech.io

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <windows.h>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "include/InfinityClient.h"

namespace
{
class Module
{
public:
    Module() : handle_(LoadLibraryA("Infinity.dll"))
    {
        if (!handle_)
            throw std::runtime_error("Could not load Infinity.dll (Windows error " +
                                     std::to_string(GetLastError()) + ")");
    }

    Module(const Module&) = delete;
    Module& operator=(const Module&) = delete;
    ~Module() { FreeLibrary(handle_); }

    template <typename T> T Load(const char* name) const
    {
        const auto fn = reinterpret_cast<T>(GetProcAddress(handle_, name));
        if (!fn) throw std::runtime_error(std::string("Missing DLL export: ") + name);
        return fn;
    }

private:
    HMODULE handle_;
};

void PrintBits(const char* label, const std::vector<bool>& bits)
{
    std::cout << label;
    for (bool bit : bits) std::cout << (bit ? '1' : '0');
    std::cout << '\n';
}
}

int main()
{
    try
    {
        Module dll;
        using InitializeFn = decltype(&InitializeLicense);
        using ErrorFn = decltype(&GetLastLicenseError);
        const auto initialize = dll.Load<InitializeFn>("InitializeLicense");
        const auto getError = dll.Load<ErrorFn>("GetLastLicenseError");
        if (!initialize())
        {
            const char* message = getError();
            throw std::runtime_error(message ? message : "License initialization failed");
        }

        InfinityClient client;
        client.Clear_All();
        const std::vector<bool> input{true, false, true, false,
                                      true, false, true, false};
        PrintBits("Input: ", input);
        client.PushBoolVec(input);
        client.LaunchCompression();
        const std::string shareChain = client.GetShareChain();
        std::cout << "Share chain: " << shareChain << '\n';
        client.UncompressShareChain(shareChain);
        const std::vector<bool> output = client.GetBoolVec();
        PrintBits("Received: ", output);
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
