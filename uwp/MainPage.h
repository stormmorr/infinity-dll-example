#pragma once

#include "MainPage.xaml.g.h"

namespace winrt::InfinityUwpTest::implementation
{
    struct MainPage : MainPageT<MainPage>
    {
        MainPage() = default;
        void ClickHandler(Windows::Foundation::IInspectable const& sender,
                          Windows::UI::Xaml::RoutedEventArgs const& args);
    };
}

namespace winrt::InfinityUwpTest::factory_implementation
{
    struct MainPage : MainPageT<MainPage, implementation::MainPage>
    {
    };
}
