#ifndef SHARED_H
#define SHARED_H

const char* SHM_NAME = "/shm_lab";
const int SHM_SIZE = 4096;

struct SharedMem {
    int command;      // 0=idle, 1=request data, 2=quit
    int response;     // 0=no data, 1=data ready
    int write_count;  // how many writes so far
    char data[4080];  // payload
};

#endif
