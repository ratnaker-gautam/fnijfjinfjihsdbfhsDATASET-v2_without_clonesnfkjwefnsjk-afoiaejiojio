//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_PATH 1024
#define BACKUP_FOLDER "/home/user/backups/"
#define BACKUP_EXTENSION ".bak"

// Function to get current timestamp
char* get_timestamp() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char *timestamp = (char *)malloc(20);
    strftime(timestamp, 20, "%Y%m%d%H%M%S", t);
    return timestamp;
}

// Function to create backup folder if it doesn't exist
void create_backup_folder() {
    struct stat st = {0};
    if (stat(BACKUP_FOLDER, &st) == -1) {
        mkdir(BACKUP_FOLDER, 0700);
    }
}

// Function to backup a file
int backup_file(const char *file_path) {
    FILE *source_file, *backup_file;
    char backup_path[MAX_PATH];
    char *timestamp = get_timestamp();
    
    snprintf(backup_path, sizeof(backup_path), "%s%s_%s%s", BACKUP_FOLDER, file_path, timestamp, BACKUP_EXTENSION);
    
    source_file = fopen(file_path, "rb");
    if (!source_file) {
        fprintf(stderr, "Error: Could not open source file %s\n", file_path);
        free(timestamp);
        return -1;
    }

    backup_file = fopen(backup_path, "wb");
    if (!backup_file) {
        fprintf(stderr, "Error: Could not create backup file %s\n", backup_path);
        fclose(source_file);
        free(timestamp);
        return -1;
    }

    char buffer[1024];
    size_t n;

    while ((n = fread(buffer, 1, sizeof(buffer), source_file)) > 0) {
        fwrite(buffer, 1, n, backup_file);
    }

    fclose(source_file);
    fclose(backup_file);
    free(timestamp);
    printf("Backup of %s created at %s\n", file_path, backup_path);
    
    return 0;
}

// Function to restore a file
int restore_file(const char *backup_file_path, const char *restore_path) {
    FILE *backup_file, *restore_file;
    
    backup_file = fopen(backup_file_path, "rb");
    if (!backup_file) {
        fprintf(stderr, "Error: Could not open backup file %s\n", backup_file_path);
        return -1;
    }

    restore_file = fopen(restore_path, "wb");
    if (!restore_file) {
        fprintf(stderr, "Error: Could not create restore file %s\n", restore_path);
        fclose(backup_file);
        return -1;
    }

    char buffer[1024];
    size_t n;

    while ((n = fread(buffer, 1, sizeof(buffer), backup_file)) > 0) {
        fwrite(buffer, 1, n, restore_file);
    }

    fclose(backup_file);
    fclose(restore_file);
    printf("Restored from %s to %s\n", backup_file_path, restore_path);

    return 0;
}

// Main function to interface with the user
int main() {
    char command[100];
    char file_path[MAX_PATH];
    char restore_path[MAX_PATH];
    
    create_backup_folder();

    while (1) {
        printf("Futuristic File Backup System\n");
        printf("Commands:\n");
        printf("1. backup <file_path>\n");
        printf("2. restore <backup_file_path> <restore_path>\n");
        printf("3. exit\n");
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        
        char *token = strtok(command, " \n");
        if (!token) continue;

        if (strcmp(token, "backup") == 0) {
            token = strtok(NULL, " \n");
            if (token) {
                strncpy(file_path, token, MAX_PATH);
                backup_file(file_path);
            } else {
                printf("Error: No file path specified for backup\n");
            }
        } else if (strcmp(token, "restore") == 0) {
            token = strtok(NULL, " \n");
            if (token) {
                strncpy(file_path, token, MAX_PATH);
                token = strtok(NULL, " \n");
                if (token) {
                    strncpy(restore_path, token, MAX_PATH);
                    restore_file(file_path, restore_path);
                } else {
                    printf("Error: No restore path specified\n");
                }
            } else {
                printf("Error: No backup file path specified for restore\n");
            }
        } else if (strcmp(token, "exit") == 0) {
            printf("Exiting the Futuristic File Backup System. Goodbye!\n");
            break;
        } else {
            printf("Error: Unrecognized command\n");
        }
    }
    
    return 0;
}