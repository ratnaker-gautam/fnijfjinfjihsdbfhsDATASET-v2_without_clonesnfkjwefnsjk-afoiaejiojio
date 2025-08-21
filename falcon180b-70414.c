//Falcon-180B DATASET v1.0 Category: System administration ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>

#define PAGE_SIZE 4096
#define STACK_SIZE 1024*1024

char *stack;

void child(void *arg) {
    char *p = arg;
    printf("Child process started with argument: %s\n", p);
    sleep(1);
    exit(0);
}

int main() {
    int fd;
    char *filename = "test.txt";
    stack = mmap(NULL, STACK_SIZE, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
    if (stack == MAP_FAILED) {
        perror("mmap");
        return 1;
    }
    printf("Stack address: %p\n", stack);
    fd = open(filename, O_RDWR|O_CREAT, 0666);
    if (fd == -1) {
        perror("open");
        return 1;
    }
    write(fd, "Hello world!\n", 13);
    lseek(fd, 0, SEEK_SET);
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    }
    if (pid == 0) {
        close(fd);
        char *args[] = {"child", filename, NULL};
        execve("./child", args, NULL);
        perror("execve");
        return 1;
    }
    wait(NULL);
    close(fd);
    munmap(stack, STACK_SIZE);
    return 0;
}