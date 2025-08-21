//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_FILENAME_LENGTH 256
#define DEFAULT_BACKUP_DIR "backup"

// Function to create a backup directory
int create_backup_directory(const char *path) {
    struct stat st = {0};

    if (stat(path, &st) == -1) {
        return mkdir(path, 0700);
    }
    return 0;
}

// Function to copy a file
int copy_file(const char *source, const char *destination) {
    FILE *src = fopen(source, "rb");
    if (src == NULL) {
        perror("Source file open error");
        return -1;
    }

    FILE *dest = fopen(destination, "wb");
    if (dest == NULL) {
        fclose(src);
        perror("Destination file open error");
        return -1;
    }

    char buffer[1024];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        fwrite(buffer, 1, bytes, dest);
    }

    fclose(src);
    fclose(dest);
    return 0;
}

// Function to generate a backup filename
void generate_backup_filename(const char *filename, char *backup_filename) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(backup_filename, MAX_FILENAME_LENGTH, "%Y%m%d_%H%M%S", t);
    snprintf(backup_filename + strlen(backup_filename), MAX_FILENAME_LENGTH - strlen(backup_filename), "_%s", filename);
}

// Main function that performs the backup operation
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file_to_backup>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *source_file = argv[1];
    char backup_filename[MAX_FILENAME_LENGTH];
    char destination_file[MAX_FILENAME_LENGTH];

    // Create a backup directory
    if (create_backup_directory(DEFAULT_BACKUP_DIR) != 0) {
        perror("Failed to create backup directory");
        return EXIT_FAILURE;
    }

    // Generate a unique backup filename
    generate_backup_filename(source_file, backup_filename);
    snprintf(destination_file, sizeof(destination_file), "%s/%s", DEFAULT_BACKUP_DIR, backup_filename);

    // Perform the file backup
    if (copy_file(source_file, destination_file) != 0) {
        fprintf(stderr, "Backup failed for %s\n", source_file);
        return EXIT_FAILURE;
    }

    printf("Backup of %s created successfully as %s\n", source_file, destination_file);
    return EXIT_SUCCESS;
}