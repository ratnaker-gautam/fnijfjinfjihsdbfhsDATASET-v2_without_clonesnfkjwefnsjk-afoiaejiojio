//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>

#define MAX_PATH_LENGTH 1024
#define BACKUP_FOLDER "backup/"
#define DATE_TIME_FORMAT "%Y-%m-%d_%H-%M-%S"

// Function to create a directory if it does not exist
void create_backup_directory() {
    struct stat st = {0};
    if (stat(BACKUP_FOLDER, &st) == -1) {
        if (mkdir(BACKUP_FOLDER, 0700) != 0) {
            perror("Failed to create backup directory");
            exit(EXIT_FAILURE);
        }
        printf("Backup directory created: %s\n", BACKUP_FOLDER);
    } else {
        printf("Backup directory already exists: %s\n", BACKUP_FOLDER);
    }
}

// Function to get the current date and time as a string
void get_current_time(char *buffer, size_t size) {
    time_t rawtime;
    struct tm *timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(buffer, size, DATE_TIME_FORMAT, timeinfo);
}

// Function to generate the backup file name
void generate_backup_file_name(const char *original_file, char *backup_file) {
    char timestamp[20];
    get_current_time(timestamp, sizeof(timestamp));
    snprintf(backup_file, MAX_PATH_LENGTH, "%s%s_backup_%s", BACKUP_FOLDER, original_file, timestamp);
}

// Function to copy the content of one file to another
void copy_file(const char *source, const char *destination) {
    FILE *src = fopen(source, "r");
    if (src == NULL) {
        perror("Failed to open source file");
        exit(EXIT_FAILURE);
    }

    FILE *dest = fopen(destination, "w");
    if (dest == NULL) {
        fclose(src);
        perror("Failed to open destination file");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), src)) != 0) {
        fwrite(buffer, 1, bytes, dest);
    }

    fclose(src);
    fclose(dest);
    printf("Backup created successfully: %s\n", destination);
}

// Main function that drives the file backup process
int main(int argc, char *argv[]) {
    // Check if appropriate arguments are given
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file_to_backup>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Create backup directory
    create_backup_directory();

    // Prepare to backup the specified file
    char backup_file[MAX_PATH_LENGTH];
    generate_backup_file_name(argv[1], backup_file);

    // Perform the file copy
    copy_file(argv[1], backup_file);

    // Success message
    printf("Backup of '%s' has been saved as '%s'. Have a great day!\n", argv[1], backup_file);
    return 0;
}