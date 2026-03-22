#ifndef SHARED_H
#define SHARED_H

#include <iostream>
#include <cstring>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

const char* SHM_NAME = "/shm_lab";
const int SHM_SIZE = 4096;

struct SharedMem {
    int command;      // 0=idle, 1=request data, 2=quit
    int response;     // 0=no data, 1=data ready
    int write_count;  // how many writes so far
    char data[4080];  // payload
};

class ShmManager {
public:
    ShmManager() : shm_(nullptr), owner_(false) {}

    ~ShmManager() {
        close();
    }

    // Open or create the shared memory segment
    bool open() {
        int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
        if (fd == -1) {
            perror("shm_open");
            return false;
        }

        if (ftruncate(fd, SHM_SIZE) == -1) {
            perror("ftruncate");
            ::close(fd);
            return false;
        }

        void* ptr = mmap(nullptr, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
        ::close(fd);
        if (ptr == MAP_FAILED) {
            perror("mmap");
            return false;
        }

        shm_ = static_cast<SharedMem*>(ptr);
        return true;
    }

    // Unmap and optionally unlink (remove) the shm object
    void close(bool unlink = false) {
        if (shm_) {
            munmap(shm_, SHM_SIZE);
            shm_ = nullptr;
        }
        if (unlink) {
            shm_unlink(SHM_NAME);
        }
    }

    SharedMem* get() { return shm_; }

private:
    SharedMem* shm_;
    bool owner_;
};

#endif
