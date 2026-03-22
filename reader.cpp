#include "shared.h"

int main() {
    ShmManager mgr;
    if (!mgr.open()) return 1;

    SharedMem* shm = mgr.get();
    std::cout << "Reader: attached. Commands: 'w' = request write, 'q' = quit" << std::endl;

    std::string input;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);

        if (input == "w") {
            shm->command = 1;
            while (shm->response == 0) {
                usleep(50000);
            }
            std::cout << "Reader: got \"" << shm->data << "\"" << std::endl;
            shm->response = 0;
        } else if (input == "q") {
            shm->command = 2;
            std::cout << "Reader: sent quit, exiting" << std::endl;
            break;
        } else {
            std::cout << "Unknown command. Use 'w' or 'q'." << std::endl;
        }
    }

    mgr.close(true);  // unlink shm on exit
    return 0;
}
