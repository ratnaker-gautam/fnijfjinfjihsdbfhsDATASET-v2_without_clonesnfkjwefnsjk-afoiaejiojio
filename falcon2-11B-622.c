//Falcon2-11B DATASET v1.0 Category: System event logger ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <signal.h>

void handler(int sig) {
    fprintf(stderr, "Error: Process %d received signal %d\n", getpid(), sig);
    exit(1);
}

void init_logger() {
    struct stat st;
    char* logfile = "/var/log/c_system_events.log";
    if (stat(logfile, &st)!= -1) {
        fprintf(stderr, "Logfile exists\n");
        exit(1);
    }
    int fd = open(logfile, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd == -1) {
        perror("Failed to open logfile");
        exit(1);
    }
    if (ftruncate(fd, 0)!= 0) {
        perror("Failed to truncate logfile");
        exit(1);
    }
    if (fcntl(fd, F_SETFL, O_NONBLOCK)!= 0) {
        perror("Failed to set non-blocking flag");
        exit(1);
    }
    int mmap_result = mmap(NULL, 1024 * 1024, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mmap_result == -1) {
        perror("Failed to map memory");
        exit(1);
    }
    int fd_log = open("/dev/null", O_RDWR);
    if (fd_log == -1) {
        perror("Failed to open /dev/null");
        exit(1);
    }
    dup2(fd_log, 1);
    dup2(fd_log, 2);
    dup2(fd_log, 3);
    close(fd_log);
    int pid = fork();
    if (pid == -1) {
        perror("Failed to fork");
        exit(1);
    }
    if (pid == 0) {
        close(fd);
        close(fd_log);
        char buffer[1024];
        while (1) {
            sprintf(buffer, "[%d] Event: %s\n", getpid(), "Dummy event");
            write(fd, buffer, strlen(buffer));
            usleep(100000);
        }
    }
    else {
        close(fd_log);
        wait(NULL);
    }
    munmap(mmap_result, 1024 * 1024);
    close(fd);
    close(fd_log);
    unlink(logfile);
}

int main() {
    signal(SIGINT, handler);
    init_logger();
    return 0;
}