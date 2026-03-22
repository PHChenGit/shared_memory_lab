#include "shared.h"

int main() {
    ShmManager mgr;
    if (!mgr.open()) return 1;
    std::cout << "Write shm open\n";

    SharedMem* shm = mgr.get();
    // Only init writer-owned fields; do NOT zero command —
    // the reader may have already written a command before we started
    shm->response = 0;
    shm->write_count = 0;

    std::cout << "Writer: waiting for commands..." << std::endl;
    if (shm->command != 0) {
        std::cout << "Writer: found pending command=" << shm->command << std::endl;
    }

    while (true) {
        if (shm->command == 1) {
            shm->write_count++;
            std::string msg = "Message #" + std::to_string(shm->write_count) + " from writer";
            std::strncpy(shm->data, msg.c_str(), sizeof(shm->data) - 1);
            shm->data[sizeof(shm->data) - 1] = '\0';
            std::cout << "Writer: wrote \"" << msg << "\"" << std::endl;
            shm->command = 0;
            shm->response = 1;
        } else if (shm->command == 2) {
            std::cout << "Writer: received quit command" << std::endl;
            break;
        }
        usleep(100000);
    }

    return 0;
}
