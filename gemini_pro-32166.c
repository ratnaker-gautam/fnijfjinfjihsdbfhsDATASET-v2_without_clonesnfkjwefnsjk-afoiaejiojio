//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/sysinfo.h>

// Custom colors for the terminal
#define RED "\x1b[31m"
#define GREEN "\x1b[32m"
#define YELLOW "\x1b[33m"
#define BLUE "\x1b[34m"
#define MAGENTA "\x1b[35m"
#define CYAN "\x1b[36m"
#define WHITE "\x1b[37m"
#define RESET "\x1b[0m"

// Function to print system information
void print_system_info() {
    // Get system information
    struct sysinfo info;
    sysinfo(&info);

    // Print system information
    printf("%sWhoaaaa!!%s Here's some surprising info about your system:%s\n", YELLOW, RED, RESET);
    printf("%sTotal RAM:%s %ld MB\n", GREEN, BLUE, info.totalram / 1024 / 1024);
    printf("%sFree RAM:%s %ld MB\n", GREEN, BLUE, info.freeram / 1024 / 1024);
    printf("%sNumber of processes:%s %d\n", GREEN, BLUE, info.procs);
    printf("%sLoad average (1 minute):%s %.2f\n", GREEN, BLUE, info.loads[0] / 65536.0);
    printf("%sLoad average (5 minutes):%s %.2f\n", GREEN, BLUE, info.loads[1] / 65536.0);
    printf("%sLoad average (15 minutes):%s %.2f\n", GREEN, BLUE, info.loads[2] / 65536.0);
}

// Function to print process information
void print_process_info(pid_t pid) {
    // Open the process status file
    char filename[256];
    snprintf(filename, sizeof(filename), "/proc/%d/status", pid);
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening process status file");
        return;
    }

    // Read the process status file
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Print the process information
        printf("%s%s%s", MAGENTA, line, RESET);
    }

    // Close the process status file
    fclose(file);
}

// Main function
int main() {
    // Print system information
    print_system_info();

    // Get the current process ID
    pid_t pid = getpid();

    // Print the current process information
    printf("%s%s%s\n", CYAN, "Current process information:", RESET);
    print_process_info(pid);

    return 0;
}