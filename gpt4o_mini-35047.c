//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

// Function to get the current time as a formatted string
void get_current_time(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, size, "%Y%m%d_%H%M%S", t);
}

// Function to create a backup of the specified file
int create_backup(const char *src_file, const char *backup_dir) {
    FILE *src, *dest;
    char dest_file[256];
    char timestamp[20];
    char buffer[BUFFER_SIZE];
    size_t bytes;

    // Open the source file
    src = fopen(src_file, "rb");
    if (!src) {
        perror("Failed to open source file");
        return -1;
    }

    // Create the backup file name
    get_current_time(timestamp, sizeof(timestamp));
    snprintf(dest_file, sizeof(dest_file), "%s/%s_%s.bak", backup_dir, basename((char *)src_file), timestamp);

    // Open the destination/back up file
    dest = fopen(dest_file, "wb");
    if (!dest) {
        perror("Failed to create backup file");
        fclose(src);
        return -1;
    }

    // Copy the file contents
    while ((bytes = fread(buffer, 1, BUFFER_SIZE, src)) > 0) {
        fwrite(buffer, 1, bytes, dest);
    }

    fclose(src);
    fclose(dest);
    printf("Backup created successfully: %s\n", dest_file);
    return 0;
}

// Function to validate if a directory exists
int validate_directory(const char *dir) {
    struct stat info;
    if (stat(dir, &info) != 0) {
        perror("Backup directory does not exist");
        return 0;
    } else if (info.st_mode & S_IFDIR) {
        return 1; // It is a directory
    } else {
        perror("Backup path is not a directory");
        return 0;
    }
}

int main() {
    char src_file[256], backup_dir[256];

    printf("C File Backup System\n");
    printf("---------------------\n");

    // Prompt user for the source file
    printf("Enter the path of the file to backup: ");
    fgets(src_file, sizeof(src_file), stdin);
    src_file[strcspn(src_file, "\n")] = 0; // Remove trailing newline

    // Prompt user for the backup directory
    printf("Enter the backup directory path: ");
    fgets(backup_dir, sizeof(backup_dir), stdin);
    backup_dir[strcspn(backup_dir, "\n")] = 0; // Remove trailing newline

    // Validate backup directory
    if (!validate_directory(backup_dir)) {
        return 1;
    }

    // Create backup
    if (create_backup(src_file, backup_dir) != 0) {
        return 1;
    }

    return 0;
}