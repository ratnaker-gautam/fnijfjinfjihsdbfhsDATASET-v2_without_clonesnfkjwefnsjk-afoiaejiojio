//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

// Function Prototypes
void display_welcome_message();
void backup_file(const char *source_file, const char *destination_directory);
int check_if_directory_exists(const char *path);

int main(int argc, char *argv[]) {
    display_welcome_message();

    char source_file[256];
    char destination_directory[256];

    // Get the file to backup from user
    printf("Enter the path of the file you want to backup: ");
    fgets(source_file, sizeof(source_file), stdin);
    source_file[strcspn(source_file, "\n")] = 0; // Remove the newline character

    // Get the destination directory from user
    printf("Enter the backup destination directory: ");
    fgets(destination_directory, sizeof(destination_directory), stdin);
    destination_directory[strcspn(destination_directory, "\n")] = 0; // Remove the newline character

    // Check if destination directory exists
    if (!check_if_directory_exists(destination_directory)) {
        printf("The destination directory does not exist. Please create it and try again.\n");
        exit(EXIT_FAILURE);
    }

    // Perform the backup
    backup_file(source_file, destination_directory);

    return 0;
}

void display_welcome_message() {
    printf("=====================================\n");
    printf(" Welcome to the File Backup System! \n");
    printf("=====================================\n");
    printf(" This program will help you backup your files with ease.\n");
    printf(" Please follow the prompts to select the file and destination.\n");
    printf("=====================================\n");
}

void backup_file(const char *source_file, const char *destination_directory) {
    char backup_file_path[512];
    snprintf(backup_file_path, sizeof(backup_file_path), "%s/backup_%s", destination_directory, source_file);

    // Open the source file
    FILE *source_fp = fopen(source_file, "rb");
    if (source_fp == NULL) {
        printf("Error: Unable to open the source file. Please check the path and try again.\n");
        return;
    }

    // Open the backup file
    FILE *dest_fp = fopen(backup_file_path, "wb");
    if (dest_fp == NULL) {
        printf("Error: Unable to create the backup file. Please check your permissions.\n");
        fclose(source_fp);
        return;
    }

    // Copying the file contents
    char buffer[1024];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), source_fp)) > 0) {
        fwrite(buffer, 1, bytes_read, dest_fp);
    }

    printf("Backup completed successfully! Backup file created at: %s\n", backup_file_path);

    // Close the files
    fclose(source_fp);
    fclose(dest_fp);
}

int check_if_directory_exists(const char *path) {
    struct stat statbuf;
    return (stat(path, &statbuf) == 0 && S_ISDIR(statbuf.st_mode));
}