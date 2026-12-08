#include "pch.h"
#include "App.h"
#include "MainPage.h"

using namespace winrt;
using namespace Windows::ApplicationModel;
using namespace Windows::ApplicationModel::Activation;
using namespace Windows::UI::Xaml;
using namespace Windows::UI::Xaml::Controls;
using namespace Windows::UI::Xaml::Navigation;
using namespace InfinityUwpTest;
using namespace InfinityUwpTest::implementation;

App::App()
{
    Suspending({ this, &App::OnSuspending });
}

void App::OnLaunched(LaunchActivatedEventArgs const& args)
{
    Frame rootFrame{ nullptr };
    if (auto content = Window::Current().Content())
        rootFrame = content.try_as<Frame>();

    if (!rootFrame)
    {
        rootFrame = Frame();
        rootFrame.NavigationFailed({ this, &App::OnNavigationFailed });
        Window::Current().Content(rootFrame);
    }

    if (!rootFrame.Content())
        rootFrame.Navigate(xaml_typename<InfinityUwpTest::MainPage>(), box_value(args.Arguments()));

    Window::Current().Activate();
}

void App::OnSuspending(IInspectable const&, SuspendingEventArgs const&)
{
}

void App::OnNavigationFailed(IInspectable const&, NavigationFailedEventArgs const& args)
{
    throw hresult_error(E_FAIL, hstring(L"Failed to load page ") + args.SourcePageType().Name);
}
