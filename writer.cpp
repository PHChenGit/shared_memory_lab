#include <iostream>
#include <cstring>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "shared.h"

int main() {
    // Create shared memory object
    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (fd == -1) {
        perror("shm_open");
        return 1;
    }
    std::cout << "Write shm open\n";

    if (ftruncate(fd, SHM_SIZE) == -1) {
        perror("ftruncate");
        return 1;
    }

    void* ptr = mmap(nullptr, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) {
        perror("mmap");
        return 1;
    }
    close(fd);

    SharedMem* shm = static_cast<SharedMem*>(ptr);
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
            // Reader requested data
            shm->write_count++;
            std::string msg = "Message #" + std::to_string(shm->write_count) + " from writer";
            std::strncpy(shm->data, msg.c_str(), sizeof(shm->data) - 1);
            shm->data[sizeof(shm->data) - 1] = '\0';
            std::cout << "Writer: wrote \"" << msg << "\"" << std::endl;
            shm->command = 0;   // clear command
            shm->response = 1;  // signal data is ready
        } else if (shm->command == 2) {
            // Reader asked to quit
            std::cout << "Writer: received quit command" << std::endl;
            break;
        }
        usleep(100000); // poll every 100ms
    }

    munmap(ptr, SHM_SIZE);
    return 0;
}
