#include "scheduler.h"
#include <iostream>
#include <stdexcept>

// Quyen ghep test; moi nguoi them test cho phan cua minh
int main() {
    try {
        runSJF({{"P1", 0, 8}});
        runSRTF({{"P1", 0, 8}});
        std::cout << "Chay duoc, hay them test\n";
    } catch (const std::logic_error& e) {
        std::cout << "Chua xong: " << e.what() << '\n';
    }
    return 0;
}
