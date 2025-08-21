//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_PATH 1024
#define BACKUP_DIR "/backup"
#define TIMESTAMP_SIZE 20

void create_backup_directory() {
    struct stat st = {0};
    
    if (stat(BACKUP_DIR, &st) == -1) {
        if (mkdir(BACKUP_DIR, 0700) != 0) {
            perror("Failed to create backup directory");
            exit(EXIT_FAILURE);
        }
        printf("Backup directory created: %s\n", BACKUP_DIR);
    } else {
        printf("Backup directory already exists: %s\n", BACKUP_DIR);
    }
}

void generate_timestamp(char *buffer) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, TIMESTAMP_SIZE, "%Y%m%d_%H%M%S", t);
}

void backup_file(const char *source) {
    char backup_path[MAX_PATH];
    char timestamp[TIMESTAMP_SIZE];
    
    generate_timestamp(timestamp);
    
    // Construct the backup filename
    snprintf(backup_path, sizeof(backup_path), "%s/%s_%s.bak", BACKUP_DIR, source, timestamp);
    
    // Open the source file in read mode
    FILE *src_file = fopen(source, "rb");
    if (src_file == NULL) {
        perror("Error opening source file");
        return;
    }
    
    // Open the backup file in write mode
    FILE *dest_file = fopen(backup_path, "wb");
    if (dest_file == NULL) {
        perror("Error creating backup file");
        fclose(src_file);
        return;
    }
    
    // Copy the content from source to backup file
    char buffer[1024];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), src_file)) > 0) {
        fwrite(buffer, 1, bytes, dest_file);
    }

    fclose(src_file);
    fclose(dest_file);
    printf("Backup created: %s\n", backup_path);
}

void show_usage(const char *program_name) {
    printf("Usage: %s <file1> <file2> ... <fileN>\n", program_name);
    printf("Creates backups of specified files in the backup directory: %s\n", BACKUP_DIR);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        show_usage(argv[0]);
        return EXIT_FAILURE;
    }

    create_backup_directory();

    for (int i = 1; i < argc; i++) {
        backup_file(argv[i]);
    }

    printf("Backup operation completed successfully!\n");
    return EXIT_SUCCESS;
}