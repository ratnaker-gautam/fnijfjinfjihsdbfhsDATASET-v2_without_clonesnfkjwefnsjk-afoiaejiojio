//Falcon-180B DATASET v1.0 Category: System administration ; Style: Ada Lovelace
/*
 * File: sysadmin.c
 * Author: [Your Name Here]
 * Date: [Date Here]
 *
 * This program demonstrates various system administration tasks in C,
 * such as process management, memory allocation, and file I/O.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

#define PAGE_SIZE 4096

int main() {
    int fd;
    char *buffer;
    pid_t child_pid;

    // Allocate a shared memory segment
    fd = shm_open("/shared_memory", O_CREAT | O_RDWR, 0666);
    if (fd == -1) {
        perror("shm_open");
        return 1;
    }

    if (ftruncate(fd, PAGE_SIZE) == -1) {
        perror("ftruncate");
        return 1;
    }

    buffer = mmap(NULL, PAGE_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (buffer == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    // Fork a child process
    child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        return 1;
    } else if (child_pid == 0) {
        // Child process writes to shared memory
        sprintf(buffer, "Hello from child process (PID %d)!", getpid());
        printf("Child wrote to shared memory.\n");
    } else {
        // Parent process reads from shared memory
        wait(NULL);
        printf("Parent read from shared memory: %s\n", buffer);
    }

    munmap(buffer, PAGE_SIZE);
    close(fd);
    return 0;
}