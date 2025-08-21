//Falcon2-11B DATASET v1.0 Category: System process viewer ; Style: Cryptic
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    int status;
    int child_status;
    pid_t child_pid;

    // Get the current process ID
    pid = getpid();

    // Create a child process
    if ( ( child_pid = fork()) == 0 ) {
        // The child process
        printf("Child process started with PID %d\n", getpid());

        // Create a second child process
        if ( ( child_status = fork())!= 0 ) {
            // The second child process
            printf("Second child process started with PID %d\n", getpid());

            // Wait for the first child process to finish
            waitpid(child_pid, &status, 0);
            printf("Child process %d exited with status %d\n", child_pid, status);
        } else {
            // The second child process
            printf("Second child process started with PID %d\n", getpid());

            // Wait for the first child process to finish
            waitpid(child_pid, &status, 0);
            printf("Child process %d exited with status %d\n", child_pid, status);

            // Create a third child process
            if ( ( child_status = fork())!= 0 ) {
                // The third child process
                printf("Third child process started with PID %d\n", getpid());

                // Wait for the second child process to finish
                waitpid(child_pid, &status, 0);
                printf("Child process %d exited with status %d\n", child_pid, status);

                // Wait for the third child process to finish
                waitpid(child_pid, &status, 0);
                printf("Child process %d exited with status %d\n", child_pid, status);
            } else {
                // The third child process
                printf("Third child process started with PID %d\n", getpid());

                // Wait for the second child process to finish
                waitpid(child_pid, &status, 0);
                printf("Child process %d exited with status %d\n", child_pid, status);

                // Wait for the third child process to finish
                waitpid(child_pid, &status, 0);
                printf("Child process %d exited with status %d\n", child_pid, status);
            }
        }
    } else {
        // The parent process
        printf("Parent process started with PID %d\n", getpid());

        // Wait for the child process to finish
        waitpid(child_pid, &status, 0);
        printf("Child process %d exited with status %d\n", child_pid, status);
    }

    return 0;
}