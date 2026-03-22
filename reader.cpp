#include <iostream>
#include <cstring>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "shared.h"

int main() {
    // Open existing shared memory (read-write so we can send commands)
    int fd = shm_open(SHM_NAME, O_RDWR, 0666);
    if (fd == -1) {
        perror("shm_open");
        std::cerr << "Reader: make sure writer is running first" << std::endl;
        return 1;
    }

    void* ptr = mmap(nullptr, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) {
        perror("mmap");
        return 1;
    }
    close(fd);

    SharedMem* shm = static_cast<SharedMem*>(ptr);
    std::cout << "Reader: attached. Commands: 'w' = request write, 'q' = quit" << std::endl;

    std::string input;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);

        if (input == "w") {
            shm->command = 1;  // request data
            // Wait for writer to respond
            while (shm->response == 0) {
                usleep(50000);
            }
            std::cout << "Reader: got \"" << shm->data << "\"" << std::endl;
            shm->response = 0;  // acknowledge
        } else if (input == "q") {
            shm->command = 2;  // tell writer to quit
            std::cout << "Reader: sent quit, exiting" << std::endl;
            break;
        } else {
            std::cout << "Unknown command. Use 'w' or 'q'." << std::endl;
        }
    }

    munmap(ptr, SHM_SIZE);
    shm_unlink(SHM_NAME);
    return 0;
}
