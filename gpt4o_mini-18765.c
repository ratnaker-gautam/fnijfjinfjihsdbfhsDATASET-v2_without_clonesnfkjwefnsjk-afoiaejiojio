//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PROCESSES 100
#define BUF_SIZE 256

// Function to get RAM usage details of processes
void get_ram_usage() {
    FILE *fp;
    char buf[BUF_SIZE];
    char *line;
    char *token;
    float total_memory = 0.0;

    // Clear the screen to provide a vibrant user experience!
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
    printf("🎉 Welcome to the RAM Usage Monitor! 🎉\n");
    printf("===============================================\n");
    
    // Open the file containing memory information
    fp = fopen("/proc/meminfo", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to open /proc/meminfo\n");
        exit(EXIT_FAILURE);
    }

    // Read the total RAM available
    while (fgets(buf, sizeof(buf), fp)) {
        if (strncmp(buf, "MemTotal:", 9) == 0) {
            total_memory = atof(&buf[9]);
            printf("Total Memory: %.2f kB\n", total_memory);
            break;
        }
    }
    fclose(fp);

    // Prepare to analyze processes
    printf("===============================================\n");
    printf(" 😎 Analyzing Running Processes RAM Usage... 😎 \n");
    printf("===============================================\n");
    printf("%-20s %-10s %-10s\n", "Process Name", "PID", "RAM Usage (kB)");

    // Read from /proc directory to find processes
    for (int i = 1; i < MAX_PROCESSES; i++) {
        char status_file[BUF_SIZE];
        snprintf(status_file, sizeof(status_file), "/proc/%d/status", i);

        if (access(status_file, F_OK) != -1) {
            // The process exists, open its status file
            fp = fopen(status_file, "r");
            if (fp == NULL) continue;

            // Process the status file to extract relevant details
            char cmdline_file[BUF_SIZE];
            snprintf(cmdline_file, sizeof(cmdline_file), "/proc/%d/cmdline", i);
            FILE *cmd_fp = fopen(cmdline_file, "r");

            char process_name[50];
            if (cmd_fp) {
                fgets(process_name, sizeof(process_name), cmd_fp);
                fclose(cmd_fp);
            }

            // Trim trailing newline
            process_name[strcspn(process_name, "\n")] = 0;

            // Read the RAM usage from the status file
            int ram_usage = 0;
            while (fgets(buf, sizeof(buf), fp)) {
                if (strncmp(buf, "VmSize:", 7) == 0) {
                    ram_usage = atoi(&buf[7]);
                    break;
                }
            }
            
            // Display the process information
            printf("%-20s %-10d %-10d\n", process_name, i, ram_usage);
            fclose(fp);
        }
    }

    // Closing statement
    printf("===============================================\n");
    printf("🎊 Done! Monitor your memory wisely! 🎊\n");
}

int main() {
    while (1) {
        get_ram_usage();
        printf("\nPress CTRL+C to exit or any key to refresh...\n");
        sleep(5); // Refresh every 5 seconds
    }

    return 0;
}