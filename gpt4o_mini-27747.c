//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define COMMAND_SIZE 256
#define MAX_OUTPUT 1024

void executeCommand(const char *command, char *output) {
    FILE *fp;
    char buffer[MAX_OUTPUT];
    output[0] = '\0'; // Initialize output to empty string

    /* Create a sub-process to execute the command and read its output */
    if ((fp = popen(command, "r")) == NULL) {
        perror("popen() failed");
        exit(EXIT_FAILURE);
    }

    /* Read the output a line at a time - output it. */
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        strcat(output, buffer); // Concatenate buffer to output
    }

    /* Close the file pointer and check for errors */
    if (pclose(fp) == -1) {
        perror("pclose() failed");
        exit(EXIT_FAILURE);
    }
}

void getCPUUsage() {
    char output[MAX_OUTPUT];
    executeCommand("top -bn1 | grep 'Cpu(s)'", output);
    printf("CPU Usage:\n%s", output);
}

void getMemoryUsage() {
    char output[MAX_OUTPUT];
    executeCommand("free -h", output);
    printf("Memory Usage:\n%s", output);
}

void getDiskSpace() {
    char output[MAX_OUTPUT];
    executeCommand("df -h", output);
    printf("Disk Space:\n%s", output);
}

void displaySystemInfo() {
    printf("\n------------------- System Status Report -------------------\n");
    getCPUUsage();
    getMemoryUsage();
    getDiskSpace();
    printf("------------------------------------------------------------\n");
}

int main() {
    printf("Welcome to the System Monitoring Tool\n");
    printf("Press Ctrl+C to exit at any time.\n");

    /* Loop to continuously display system info */
    while (1) {
        displaySystemInfo();
        sleep(5); // Wait for 5 seconds before refreshing the data
    }

    return 0;
}