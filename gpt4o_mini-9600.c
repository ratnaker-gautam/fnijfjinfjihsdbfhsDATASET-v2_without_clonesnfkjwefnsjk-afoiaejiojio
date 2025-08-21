//GPT-4o-mini DATASET v1.0 Category: System process viewer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <ctype.h>

#define PROC_DIR "/proc"
#define BUF_SIZE 256

void get_process_info(pid_t pid) {
    char path[BUF_SIZE];
    char buffer[BUF_SIZE];
    FILE *fp;

    // Construct the path for the status file of the process
    snprintf(path, sizeof(path), "%s/%d/status", PROC_DIR, pid);

    // Open the status file
    fp = fopen(path, "r");
    if (fp == NULL) {
        perror("Failed to open process status file");
        return;
    }

    // Read and print the process information
    printf("Process ID: %d\n", pid);
    while (fgets(buffer, sizeof(buffer), fp)) {
        // Print only useful information (Name, State, and Memory usage)
        if (strncmp(buffer, "Name:", 5) == 0 || 
            strncmp(buffer, "State:", 6) == 0 || 
            strncmp(buffer, "VmSize:", 7) == 0) {
            printf("%s", buffer);
        }
    }
    printf("\n");

    // Close the file pointer
    fclose(fp);
}

void list_processes() {
    DIR *proc_dir;
    struct dirent *entry;

    // Open the proc directory
    proc_dir = opendir(PROC_DIR);
    if (proc_dir == NULL) {
        perror("Could not open proc directory");
        return;
    }

    // Iterate through entries in the proc directory
    while ((entry = readdir(proc_dir)) != NULL) {
        if (isdigit(entry->d_name[0])) { // Check if the name is a PID
            pid_t pid = atoi(entry->d_name);
            get_process_info(pid);
        }
    }

    // Close the directory
    closedir(proc_dir);
}

void print_usage() {
    printf("Usage: process_viewer\n");
    printf("This program lists all running processes and their basic information.\n");
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        print_usage();
        return EXIT_FAILURE;
    }

    printf("Running Process Viewer...\n");
    list_processes();

    return EXIT_SUCCESS;
}