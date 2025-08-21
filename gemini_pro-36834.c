//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>

// Global variables
pid_t child_pid;
int child_status;
int intruder_detected = 0;

// Function to handle child process
void child_handler(int sig) {
    // Get the child's exit status
    waitpid(child_pid, &child_status, WNOHANG);

    // Check if the child process exited normally
    if (WIFEXITED(child_status)) {
        // If the child exited normally, print its exit status
        printf("Child process terminated with exit status: %d\n", WEXITSTATUS(child_status));
    } else {
        // If the child process did not exit normally, print an error message
        printf("Error: Child process did not exit normally\n");
        intruder_detected = 1;
    }
}

int main() {
    // Set up the signal handler
    signal(SIGCHLD, child_handler);

    // Create a child process
    child_pid = fork();

    // Check if the child process was created successfully
    if (child_pid == -1) {
        // If the child process was not created successfully, print an error message
        perror("Error: Fork failed");
        return EXIT_FAILURE;
    }

    // If the current process is the parent process, wait for the child process to finish
    if (getpid() == child_pid) {
        // If the child process is the child process, sleep for 10 seconds
        sleep(10);

        // If the child process is still running after 10 seconds, print an error message
        if (getpid() == child_pid) {
            printf("Error: Child process is still running after 10 seconds\n");
            intruder_detected = 1;
        }

        // Exit the child process
        exit(0);
    } else {
        // If the current process is the parent process, monitor the child process
        while (1) {
            // Sleep for 1 second
            sleep(1);

            // Check if the child process is still running
            if (waitpid(child_pid, &child_status, WNOHANG) == 0) {
                // If the child process is still running, print a message
                printf("Child process is still running\n");
            } else {
                // If the child process is not running, break from the loop
                break;
            }
        }
    }

    // Print a message indicating whether or not an intruder was detected
    if (intruder_detected) {
        printf("Intruder detected!\n");
    } else {
        printf("No intruder detected\n");
    }

    return EXIT_SUCCESS;
}