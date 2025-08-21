//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_FILENAME_LEN 256
#define MAX_BACKUPS 10

// Function to check if a file exists
int file_exists(const char* filename) {
    struct stat buffer;   
    return (stat(filename, &buffer) == 0); 
}

// Function to create a backup of the specified file
void backup_file(const char* original_file) {
    char backup_file[MAX_FILENAME_LEN];
    int backup_number = 0;

    // Generate the backup filename
    do {
        if (backup_number == 0) {
            snprintf(backup_file, MAX_FILENAME_LEN, "%s.bak", original_file);
        } else {
            snprintf(backup_file, MAX_FILENAME_LEN, "%s.bak.%d", original_file, backup_number);
        }
        backup_number++;
    } while (file_exists(backup_file) && backup_number < MAX_BACKUPS);

    // Check if we reached the maximum number of backups
    if (backup_number >= MAX_BACKUPS) {
        printf("Error: Maximum number of backups reached for %s\n", original_file);
        return;
    }

    // Copy the original file to the backup file
    FILE* src = fopen(original_file, "rb");
    if (!src) {
        printf("Error: Could not open original file %s for reading.\n", original_file);
        return;
    }

    FILE* dest = fopen(backup_file, "wb");
    if (!dest) {
        printf("Error: Could not create backup file %s.\n", backup_file);
        fclose(src);
        return;
    }

    char buffer[1024];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        fwrite(buffer, 1, bytes_read, dest);
    }

    printf("Backup of '%s' created: '%s'\n", original_file, backup_file);

    fclose(src);
    fclose(dest);
}

// Function to display the available backups
void display_backups(const char* original_file) {
    printf("\nAvailable backups for '%s':\n", original_file);
    for (int i = 0; i < MAX_BACKUPS; i++) {
        char backup_file[MAX_FILENAME_LEN];
        if (i == 0) {
            snprintf(backup_file, MAX_FILENAME_LEN, "%s.bak", original_file);
        } else {
            snprintf(backup_file, MAX_FILENAME_LEN, "%s.bak.%d", original_file, i);
        }

        if (file_exists(backup_file)) {
            printf(" - %s\n", backup_file);
        } else {
            break;
        }
    }
}

// Function to handle the backup command
void handle_command(const char* command) {
    if (strstr(command, "backup ") == command) {
        const char* filename = command + 7; // Move past "backup "
        while (*filename == ' ') filename++; // Skip spaces

        if (*filename == '\0') {
            printf("Error: No filename specified for backup.\n");
            return;
        }

        backup_file(filename);
        display_backups(filename);
    } else if (strcmp(command, "exit") == 0) {
        printf("Exiting the backup system... Good luck in the wasteland!\n");
        exit(0);
    } else {
        printf("Error: Unknown command. Use 'backup <filename>' or 'exit'.\n");
    }
}

int main() {
    char command[MAX_FILENAME_LEN];

    printf("Welcome to the Post-Apocalyptic File Backup System.\n");
    printf("In these harsh times, every bit of data matters. Protect it wisely!\n");

    while (1) {
        printf("\n> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }

        command[strcspn(command, "\n")] = 0; // Remove the newline character
        handle_command(command);
    }

    return 0;
}