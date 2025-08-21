//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256
#define THRESHOLD 80 // Disk space usage threshold in percentage

void check_disk_usage(const char *filesystem) {
    char command[BUFFER_SIZE];
    sprintf(command, "df -h | grep %s", filesystem); // Use df command to check disk usage

    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    char output[BUFFER_SIZE];
    while (fgets(output, sizeof(output), fp) != NULL) {
        // Extract percentage used
        int used_percentage;
        sscanf(output, "%*s %*s %*s %*s %d%%", &used_percentage); // Ignore other fields

        if (used_percentage > THRESHOLD) {
            printf("Warning: Disk usage for %s has exceeded %d%% (currently %d%%).\n", 
                   filesystem, THRESHOLD, used_percentage);
        } else {
            printf("Disk usage for %s is within safe limits: %d%%.\n", 
                   filesystem, used_percentage);
        }
    }
    pclose(fp);
}

void list_all_filesystems() {
    printf("Currently mounted filesystems:\n");
    system("df -h"); // Display all mounted filesystems and their usage
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filesystem_name>\n", argv[0]);
        list_all_filesystems();
        exit(1);
    }

    const char *filesystem = argv[1];
    printf("Checking disk usage for: %s\n", filesystem);

    check_disk_usage(filesystem);
    
    return 0; // Exit program
}