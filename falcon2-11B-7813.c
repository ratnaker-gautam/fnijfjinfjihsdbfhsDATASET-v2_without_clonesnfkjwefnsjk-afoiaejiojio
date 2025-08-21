//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: realistic
#include <stdio.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

void check_file_permissions(int pid, int status) {
    if (WIFEXITED(status)) {
        if (WEXITSTATUS(status) == 0) {
            printf("Process %d exited normally\n", pid);
        } else {
            printf("Process %d exited with error code %d\n", pid, WEXITSTATUS(status));
        }
    } else if (WIFSIGNALED(status)) {
        printf("Process %d was terminated by signal %d\n", pid, WTERMSIG(status));
    } else {
        printf("Process %d exited with unknown status %d\n", pid, status);
    }
}

void my_handler(int sig) {
    printf("Signal %d received\n", sig);
}

int main() {
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        while (1) {
            chdir("/");
            printf("Child process ID: %d\n", getpid());
            // Change the file permission
            if (chmod("test.txt", 0755) == -1) {
                perror("Failed to change file permission");
                exit(1);
            }
            // Wait for 1 second
            sleep(1);
        }
    } else if (pid > 0) {
        // Parent process
        while (1) {
            // Check file permissions
            check_file_permissions(pid, waitpid(pid, &pid, 0));
            sleep(1);
        }
    } else {
        perror("Failed to fork");
        exit(1);
    }
    return 0;
}