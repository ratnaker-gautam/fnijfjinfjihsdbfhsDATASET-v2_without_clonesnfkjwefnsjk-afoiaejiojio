//Code Llama-13B DATASET v1.0 Category: System process viewer ; Style: thoughtful
// System process viewer example program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

int main() {
    // Define the number of processes to display
    int nprocs = 10;
    // Define a buffer to store the process information
    char buffer[1024];
    // Define a pointer to the process information
    char* pinfo;
    // Define a pointer to the process name
    char* pname;
    // Define a pointer to the process status
    char* pstat;
    // Define a pointer to the process memory usage
    char* pmem;
    // Define a pointer to the process CPU usage
    char* pcpu;
    // Define a pointer to the process ID
    char* pid;

    // Open the process information file
    FILE* fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Read the first line of the file
    fgets(buffer, 1024, fp);

    // Parse the first line of the file
    pinfo = strtok(buffer, " ");
    pname = strtok(NULL, " ");
    pstat = strtok(NULL, " ");
    pmem = strtok(NULL, " ");
    pcpu = strtok(NULL, " ");
    pid = strtok(NULL, " ");

    // Print the header for the table
    printf("PID\tName\tStatus\tMemory\tCPU\n");

    // Read the remaining lines of the file
    while (fgets(buffer, 1024, fp)) {
        // Parse the line of the file
        pinfo = strtok(buffer, " ");
        pname = strtok(NULL, " ");
        pstat = strtok(NULL, " ");
        pmem = strtok(NULL, " ");
        pcpu = strtok(NULL, " ");
        pid = strtok(NULL, " ");

        // Print the information for each process
        printf("%s\t%s\t%s\t%s\t%s\n", pid, pname, pstat, pmem, pcpu);
    }

    // Close the file
    fclose(fp);

    return 0;
}