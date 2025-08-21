//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <unistd.h>

// Function to get the current timestamp as a string
void get_timestamp(char *timestamp, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(timestamp, size, "%Y%m%d_%H%M%S", t);
}

// Function to create a backup of the specified file
int create_backup(const char *filepath, const char *backup_dir) {
    char timestamp[20];
    get_timestamp(timestamp, sizeof(timestamp));

    // Extracting the filename from the filepath
    const char *filename = strrchr(filepath, '/');
    filename = filename ? filename + 1 : filepath;

    // Creating the backup filename
    char backup_filepath[512];
    snprintf(backup_filepath, sizeof(backup_filepath), "%s/%s_%s.bak", 
             backup_dir, filename, timestamp);

    // Opening the original file
    FILE *source_file = fopen(filepath, "rb");
    if (!source_file) {
        perror("Error opening source file");
        return -1;
    }

    // Opening the backup file
    FILE *dest_file = fopen(backup_filepath, "wb");
    if (!dest_file) {
        perror("Error creating backup file");
        fclose(source_file);
        return -1;
    }

    // Copying content from source file to backup file
    char buffer[4096];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), source_file)) > 0) {
        fwrite(buffer, 1, bytes, dest_file);
    }

    printf("Backup created successfully: %s\n", backup_filepath);

    // Closing the files
    fclose(source_file);
    fclose(dest_file);

    return 0;
}

int main() {
    char filepath[512];
    char backup_dir[512];

    printf("File Backup System\n");
    printf("==================\n");

    // Prompting user for the file to back up
    printf("Enter the path of the file to back up: ");
    fgets(filepath, sizeof(filepath), stdin);
    filepath[strcspn(filepath, "\n")] = 0; // Remove newline character

    // Prompting user for the backup directory
    printf("Enter the directory to save the backup: ");
    fgets(backup_dir, sizeof(backup_dir), stdin);
    backup_dir[strcspn(backup_dir, "\n")] = 0; // Remove newline character

    // Creating backup directory if it doesn't exist
    struct stat st = {0};
    if (stat(backup_dir, &st) == -1) {
        if (mkdir(backup_dir, 0700) != 0) {
            perror("Error creating backup directory");
            return -1;
        }
    }

    // Performing the backup
    if (create_backup(filepath, backup_dir) != 0) {
        fprintf(stderr, "Backup failed for %s\n", filepath);
        return -1;
    }

    printf("Backup operation completed.\n");

    return 0;
}