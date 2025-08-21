//Code Llama-13B DATASET v1.0 Category: File Backup System ; Style: accurate
/*
 * File Backup System
 *
 * This program creates a backup of a file by copying its contents to a new file
 * with a timestamp appended to its name.
 *
 * Usage:
 *  ./file_backup <file_name>
 *
 * Example:
 *  ./file_backup example.txt
 *
 * This will create a new file named example.txt.backup.YYYY-MM-DD-HH-MM-SS
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    char *file_name = argv[1];
    char backup_file_name[BUFFER_SIZE];
    char timestamp[BUFFER_SIZE];

    // Get current timestamp
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    strftime(timestamp, BUFFER_SIZE, "%Y-%m-%d-%H-%M-%S", tm);

    // Create backup file name
    snprintf(backup_file_name, BUFFER_SIZE, "%s.backup.%s", file_name, timestamp);

    // Open original file
    FILE *file = fopen(file_name, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", file_name);
        return 1;
    }

    // Open backup file
    FILE *backup_file = fopen(backup_file_name, "w");
    if (!backup_file) {
        fprintf(stderr, "Error opening file: %s\n", backup_file_name);
        fclose(file);
        return 1;
    }

    // Copy file contents to backup file
    char buffer[BUFFER_SIZE];
    while (fgets(buffer, BUFFER_SIZE, file)) {
        fputs(buffer, backup_file);
    }

    // Close files
    fclose(file);
    fclose(backup_file);

    return 0;
}