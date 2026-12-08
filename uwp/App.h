#pragma once

#include "App.xaml.g.h"

namespace winrt::InfinityUwpTest::implementation
{
    struct App : AppT<App>
    {
        App();
        void OnLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const& args);
        void OnSuspending(IInspectable const& sender, Windows::ApplicationModel::SuspendingEventArgs const& args);
        void OnNavigationFailed(IInspectable const& sender, Windows::UI::Xaml::Navigation::NavigationFailedEventArgs const& args);
    };
}
