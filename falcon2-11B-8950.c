//Falcon2-11B DATASET v1.0 Category: System process viewer ; Style: imaginative
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();
    
    if (pid == -1) {
        printf("Failed to fork process.\n");
        return 1;
    } else if (pid == 0) {
        // Child process
        printf("I am the child process with PID %d.\n", getpid());
        printf("My parent process is %d.\n", getppid());
        
        // Example of creating a new child process
        pid_t childPid = fork();
        
        if (childPid == -1) {
            printf("Failed to fork child process.\n");
            return 1;
        } else if (childPid == 0) {
            // Child process of child process
            printf("I am the grandchild process with PID %d.\n", getpid());
            printf("My parent process is %d.\n", getppid());
            printf("My grandparent process is %d.\n", getppid());
            
            // Example of creating a new grandchild process
            pid_t grandchildPid = fork();
            
            if (grandchildPid == -1) {
                printf("Failed to fork grandchild process.\n");
                return 1;
            } else if (grandchildPid == 0) {
                // Grandchild process of grandchild process
                printf("I am the great-grandchild process with PID %d.\n", getpid());
                printf("My parent process is %d.\n", getppid());
                printf("My grandparent process is %d.\n", getppid());
                printf("My great-grandparent process is %d.\n", getppid());
            }
        } else {
            // Parent process of child process
            printf("I am the parent process of child process with PID %d.\n", childPid);
            printf("My parent process is %d.\n", getppid());
        }
    } else {
        // Parent process
        printf("I am the parent process with PID %d.\n", getpid());
        printf("My parent process is %d.\n", getppid());
        
        // Wait for the child process to finish
        int status;
        waitpid(pid, &status, 0);
        
        if (WIFEXITED(status)) {
            printf("Child process exited with status %d.\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child process was terminated by signal %d.\n", WTERMSIG(status));
        } else if (WIFSTOPPED(status)) {
            printf("Child process was stopped by signal %d.\n", WSTOPSIG(status));
        } else {
            printf("Child process exited with an unknown status.\n");
        }
    }
    
    return 0;
}