//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_ARGS 10
#define MAX_CMD_LEN 1024

// Function to execute a command and print the output
void execute_cmd(const char *cmd) {
    int status;
    char *args[MAX_ARGS];
    char buffer[1024];

    // Tokenize the command into individual arguments
    int i = 0;
    char *token = strtok(cmd, " ");
    while (token != NULL && i < MAX_ARGS) {
        args[i] = token;
        token = strtok(NULL, " ");
        i++;
    }

    // Execute the command and print the output
    if (execv(args[0], args) == -1) {
        perror("execv");
    } else {
        wait(&status);
        printf("Command executed successfully\n");
    }
}

int main() {
    // Example 1: Print the system's uptime
    execute_cmd("cat /proc/uptime");

    // Example 2: Check the system's memory usage
    execute_cmd("free -m");

    // Example 3: List all running processes
    execute_cmd("ps aux");

    // Example 4: Kill a process by PID
    execute_cmd("kill 1234");

    // Example 5: Create a new user
    execute_cmd("useradd -m -s /bin/bash newuser");

    // Example 6: Create a new group
    execute_cmd("groupadd newgroup");

    // Example 7: Add a user to a group
    execute_cmd("usermod -aG newgroup newuser");

    return 0;
}