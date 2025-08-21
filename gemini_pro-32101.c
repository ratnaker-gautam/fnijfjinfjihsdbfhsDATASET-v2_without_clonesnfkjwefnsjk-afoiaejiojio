//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: scalable
#include <stdio.h>    // For printf()
#include <stdlib.h>   // For exit()
#include <unistd.h>   // For getpid() and fork()
#include <sys/types.h>// For wait()
#include <sys/wait.h> // For wait()

// Function to print process information
void print_process_info(pid_t pid, int depth) {
    // Get the process status
    int status;
    waitpid(pid, &status, WNOHANG);

    // Print the process ID and depth
    printf("%*sPID: %d", depth * 2, "", pid);

    // Check if the process is still running
    if (WIFEXITED(status)) {
        printf(" (exited with status %d)\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf(" (terminated by signal %d)\n", WTERMSIG(status));
    } else if (WIFSTOPPED(status)) {
        printf(" (stopped by signal %d)\n", WSTOPSIG(status));
    } else {
        printf(" (still running)\n");
    }
}

// Function to recursively traverse the process tree
void traverse_process_tree(pid_t pid, int depth) {
    // Print the process information
    print_process_info(pid, depth);

    // Get the children of the process
    pid_t child_pid;
    while ((child_pid = waitpid(-1, NULL, WNOHANG)) > 0) {
        // Recursively traverse the child's process tree
        traverse_process_tree(child_pid, depth + 1);
    }
}

// Main function
int main() {
    // Get the root process ID
    pid_t root_pid = getpid();

    // Recursively traverse the process tree
    traverse_process_tree(root_pid, 0);

    return 0;
}