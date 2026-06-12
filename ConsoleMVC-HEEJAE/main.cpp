#include <windows.h>
#include "Model/OrderRepository.h"
#include "Controller/OrderController.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    OrderRepository repo;
    OrderController controller(repo);
    controller.run();

    return 0;
}
