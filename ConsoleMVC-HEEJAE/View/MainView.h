#pragma once
#include <string_view>

class MainView {
public:
    static void showHeader();
    static int  showMenu();
    static void showMessage(std::string_view msg);
    static void showError(std::string_view msg);
    static void showSeparator();
};
