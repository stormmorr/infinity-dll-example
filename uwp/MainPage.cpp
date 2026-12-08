#include "pch.h"
#include "MainPage.h"
#include "MainPage.g.cpp"

#include "InfinityClient.h"

#include <stdexcept>
#include <string>
#include <vector>
#include <windows.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.h>

using namespace winrt;
using namespace Windows::UI::Xaml;

namespace
{
class Module
{
public:
    Module() : handle_(LoadPackagedLibrary(L"InfinityDll.dll", 0))
    {
        if (!handle_)
            throw std::runtime_error("Could not load InfinityDll.dll (Windows error " +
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

std::string Bits(const std::vector<bool>& bits)
{
    std::string result;
    for (bool bit : bits) result += bit ? '1' : '0';
    return result;
}

void Debug(const std::string& message)
{
    OutputDebugStringW(winrt::to_hstring(message + "\n").c_str());
}

void RunInfinity()
{
    Module dll;
    using InitializeFn = bool (*)();
    using ErrorFn = const char* (*)();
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
    Debug("Input: " + Bits(input));
    client.PushBoolVec(input);
    client.LaunchCompression();
    const std::string shareChain = client.GetShareChain();
    Debug("Share chain: " + shareChain);
    client.UncompressShareChain(shareChain);
    const std::vector<bool> output = client.GetBoolVec();
    Debug("Received: " + Bits(output));
    if (output != input) throw std::runtime_error("Round trip mismatch");
}
}

namespace winrt::InfinityUwpTest::implementation
{
    void MainPage::ClickHandler(IInspectable const&, RoutedEventArgs const&)
    {
        myButton().IsEnabled(false);
        statusText().Text(L"Running license check and bool round trip...");
        try
        {
            RunInfinity();
            myButton().Content(box_value(L"Round trip OK"));
            statusText().Text(L"Success: the recovered bools match the input.");
        }
        catch (winrt::hresult_error const& e)
        {
            OutputDebugStringW(e.message().c_str());
            OutputDebugStringW(L"\n");
            myButton().Content(box_value(L"Infinity failed - see Output"));
            statusText().Text(L"Infinity failed. See Visual Studio Output (Debug).");
        }
        catch (std::exception const& e)
        {
            Debug(std::string("Infinity error: ") + e.what());
            myButton().Content(box_value(L"Infinity failed - see Output"));
            statusText().Text(L"Infinity failed. See Visual Studio Output (Debug).");
        }
        myButton().IsEnabled(true);
    }
}
