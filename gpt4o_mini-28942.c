//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#define MAX_FILE_PATH 256
#define MAX_BACKUP_PATH 512

void get_current_time(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d_%H-%M-%S", tm_info);
}

void create_backup(const char *file_path) {
    char backup_path[MAX_BACKUP_PATH];
    char timestamp[100];

    get_current_time(timestamp, sizeof(timestamp));

    // Crafting backup file name
    snprintf(backup_path, sizeof(backup_path), "%s_backup_%s", file_path, timestamp);

    // Open the original file
    FILE *original_file = fopen(file_path, "rb");
    if (original_file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", file_path);
        return;
    }

    // Create the backup file
    FILE *backup_file = fopen(backup_path, "wb");
    if (backup_file == NULL) {
        fprintf(stderr, "Error: Could not create backup file %s\n", backup_path);
        fclose(original_file);
        return;
    }

    // Copying content
    char buffer[1024];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), original_file)) > 0) {
        fwrite(buffer, 1, bytes, backup_file);
    }

    printf("Backup of '%s' created as '%s'\n", file_path, backup_path);

    // Cleanup
    fclose(original_file);
    fclose(backup_file);
}

int file_exists(const char *file_path) {
    struct stat buffer;
    return (stat(file_path, &buffer) == 0);
}

void show_help() {
    printf("Usage: file_backup_system <file_path>\n");
    printf("Creates a timestamped backup of the specified file.\n");
}

int main(int argc, char *argv[]) {
    // If no arguments provided
    if (argc != 2) {
        show_help();
        return EXIT_FAILURE;
    }

    const char *file_path = argv[1];

    // Check if file exists
    if (!file_exists(file_path)) {
        fprintf(stderr, "Error: The file '%s' does not exist.\n", file_path);
        return EXIT_FAILURE;
    }

    // Proceed to create backup
    create_backup(file_path);

    return EXIT_SUCCESS;
}