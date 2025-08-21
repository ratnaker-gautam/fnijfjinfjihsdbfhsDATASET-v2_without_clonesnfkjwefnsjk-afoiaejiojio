//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_FILENAME_LENGTH 256
#define BACKUP_DIR "backups"

// Function to create backup directory if it doesn't exist
void create_backup_directory() {
    struct stat st = {0};
    if (stat(BACKUP_DIR, &st) == -1) {
        mkdir(BACKUP_DIR, 0700);
    }
}

// Function to get the current timestamp as a string
void get_current_timestamp(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, size, "%Y%m%d_%H%M%S", t);
}

// Function to backup a file
int backup_file(const char *file_path) {
    char backup_file_path[MAX_FILENAME_LENGTH];
    char timestamp[20];
    
    get_current_timestamp(timestamp, sizeof(timestamp));
    
    // Construct new backup file path
    snprintf(backup_file_path, sizeof(backup_file_path), "%s/%s_%s.bak", BACKUP_DIR, file_path, timestamp);
    
    FILE *source_file = fopen(file_path, "rb");
    if (source_file == NULL) {
        perror("Error opening source file");
        return -1;
    }

    FILE *backup_file = fopen(backup_file_path, "wb");
    if (backup_file == NULL) {
        perror("Error creating backup file");
        fclose(source_file);
        return -1;
    }

    // Copy the file content
    char buffer[1024];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), source_file)) > 0) {
        fwrite(buffer, 1, bytes, backup_file);
    }

    fclose(source_file);
    fclose(backup_file);
    
    printf("Backup created: %s\n", backup_file_path);
    return 0;
}

// Function to display usage instructions
void display_usage(const char *program_name) {
    printf("Usage: %s <file_to_backup>\n", program_name);
}

int main(int argc, char *argv[]) {
    // Ensure correct number of arguments
    if (argc != 2) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    // Create backup directory
    create_backup_directory();

    // Backup specified file
    const char *file_to_backup = argv[1];
    if (backup_file(file_to_backup) != 0) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}