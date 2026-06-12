#include "MainView.h"
#include <iostream>
#include <string>

void MainView::showHeader() {
    showSeparator();
    std::cout << "   반도체 시료 생산 주문 관리 시스템\n";
    showSeparator();
}

int MainView::showMenu() {
    std::cout << "\n";
    std::cout << "  1. 주문 등록\n";
    std::cout << "  2. 주문 목록 조회\n";
    std::cout << "  3. 주문 상태 변경\n";
    std::cout << "  4. 주문 취소\n";
    std::cout << "  0. 종료\n";
    std::cout << "\n선택: ";

    int choice = -1;
    std::cin >> choice;
    std::cin.ignore();
    return choice;
}

void MainView::showMessage(std::string_view msg) {
    std::cout << "[OK] " << msg << "\n";
}

void MainView::showError(std::string_view msg) {
    std::cout << "[ERROR] " << msg << "\n";
}

void MainView::showSeparator() {
    std::cout << "========================================\n";
}
