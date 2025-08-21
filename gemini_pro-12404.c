//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char** argv) {
    int pid = getpid();
    char proc_path[64];
    snprintf(proc_path, 64, "/proc/%d/status", pid);

    int fd = open(proc_path, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    char buffer[1024];
    int bytes_read = read(fd, buffer, 1024);
    if (bytes_read == -1) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }

    char* state = NULL;
    char* cpu_time = NULL;
    char* memory = NULL;

    char* line_ptr = buffer;
    while ((line_ptr = strstr(line_ptr, "Stat:")) != NULL) {
        state = line_ptr + 6;
        line_ptr = strstr(line_ptr, "\n");
    }

    line_ptr = buffer;
    while ((line_ptr = strstr(line_ptr, "utime:")) != NULL) {
        cpu_time = line_ptr + 6;
        line_ptr = strstr(line_ptr, "\n");
    }

    line_ptr = buffer;
    while ((line_ptr = strstr(line_ptr, "VmSize:")) != NULL) {
        memory = line_ptr + 7;
        line_ptr = strstr(line_ptr, "\n");
    }

    printf("PID: %d\n", pid);
    printf("State: %s\n", state);
    printf("CPU time: %s\n", cpu_time);
    printf("Memory: %s\n", memory);

    close(fd);

    return EXIT_SUCCESS;
}