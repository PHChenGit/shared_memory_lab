# Shared Memory Lab

![Demo](./assets/demo.png)

## Sequence Flow

### Basic Flow

```mermaid
sequenceDiagram
    autonumber
    participant Kernel as Kernel (/dev/shm)
    participant W as Writer Process
    participant SHM as Shared Memory<br/>(SharedMem struct)
    participant R as Reader Process
    participant U as User (stdin)

    Note over W: Startup
    W->>Kernel: shm_open(O_CREAT | O_RDWR)
    Kernel-->>W: fd
    W->>Kernel: ftruncate(fd, 4096)
    W->>Kernel: mmap(MAP_SHARED)
    Kernel-->>W: ptr → SharedMem*
    W->>SHM: command=0, response=0, write_count=0

    Note over R: Startup
    R->>Kernel: shm_open(O_RDWR)
    Kernel-->>R: fd
    R->>Kernel: mmap(MAP_SHARED)
    Kernel-->>R: ptr → same SharedMem*

    loop Writer polls every 100ms
        W->>SHM: read command
        SHM-->>W: command == 0 (idle)
    end

    Note over U,R: User types 'w'
    U->>R: "w"
    R->>SHM: command = 1

    W->>SHM: read command
    SHM-->>W: command == 1
    Note over W: write_count++
    W->>SHM: data = "Message #1 from writer"
    W->>SHM: command = 0, response = 1

    loop Reader polls every 50ms
        R->>SHM: read response
    end
    SHM-->>R: response == 1
    R->>R: print shm->data
    R->>SHM: response = 0

    Note over U,R: User types 'w' again
    U->>R: "w"
    R->>SHM: command = 1

    W->>SHM: read command
    SHM-->>W: command == 1
    Note over W: write_count++
    W->>SHM: data = "Message #2 from writer"
    W->>SHM: command = 0, response = 1

    R->>SHM: read response
    SHM-->>R: response == 1
    R->>R: print shm->data
    R->>SHM: response = 0

    Note over U,R: User types 'q'
    U->>R: "q"
    R->>SHM: command = 2

    W->>SHM: read command
    SHM-->>W: command == 2
    Note over W: break loop, munmap, exit

    R->>Kernel: munmap
    R->>Kernel: shm_unlink("/shm_lab")
    Note over R: exit
```
