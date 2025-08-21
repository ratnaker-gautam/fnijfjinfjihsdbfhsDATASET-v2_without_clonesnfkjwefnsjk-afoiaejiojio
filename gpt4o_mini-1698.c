//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_FILES 100
#define PATH_LENGTH 256
#define BACKUP_EXTENSION ".bak"

typedef struct {
    char original[PATH_LENGTH];
    char backup[PATH_LENGTH];
} FileBackup;

// Function to get the current timestamp
void get_current_timestamp(char* buffer, size_t size) {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    strftime(buffer, size, "%Y%m%d_%H%M%S", t);
}

// Function to create a backup of a file
int create_backup(const char* original) {
    char timestamp[20];
    get_current_timestamp(timestamp, sizeof(timestamp));

    char backup_filename[PATH_LENGTH];
    snprintf(backup_filename, sizeof(backup_filename), "%s_%s%s", original, timestamp, BACKUP_EXTENSION);

    FILE* original_file = fopen(original, "rb");
    if (!original_file) {
        perror("Error opening original file");
        return -1;
    }

    FILE* backup_file = fopen(backup_filename, "wb");
    if (!backup_file) {
        perror("Error creating backup file");
        fclose(original_file);
        return -1;
    }

    char buffer[1024];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), original_file)) > 0) {
        fwrite(buffer, 1, bytes, backup_file);
    }

    fclose(original_file);
    fclose(backup_file);

    printf("Backup created: %s\n", backup_filename);
    return 0;
}

// Function to list backups of a file
void list_backups(const char* original) {
    printf("Backups for: %s\n", original);
    struct stat st;
    char buffer[PATH_LENGTH];
    for (int i = 0; i < MAX_FILES; i++) {
        snprintf(buffer, sizeof(buffer), "%s_%d" BACKUP_EXTENSION, original, i);
        if (stat(buffer, &st) == 0) {
            printf(" - %s\n", buffer);
        }
    }
}

// Function to delete a backup file
int delete_backup(const char* backup) {
    if (remove(backup) == 0) {
        printf("Deleted backup: %s\n", backup);
        return 0;
    } else {
        perror("Error deleting backup");
        return -1;
    }
}

// Main function
int main() {
    FileBackup backups[MAX_FILES];
    int count = 0;
    char option;
    char filename[PATH_LENGTH];

    printf("Mathematical File Backup System\n");
    printf("Choose an option:\n");
    printf(" (a) Create Backup\n");
    printf(" (b) List Backups\n");
    printf(" (c) Delete Backup\n");
    printf(" (d) Exit\n");

    while (1) {
        printf("Option: ");
        option = getchar();
        getchar(); // Consume newline character
        switch (option) {
            case 'a':
                printf("Enter the filename to backup: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                create_backup(filename);
                break;
            case 'b':
                printf("Enter the original filename to list backups: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                list_backups(filename);
                break;
            case 'c':
                printf("Enter the backup filename to delete: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                delete_backup(filename);
                break;
            case 'd':
                printf("Exiting the program. Thank you!\n");
                return 0;
            default:
                printf("Invalid option!\n");
        }
    }
}