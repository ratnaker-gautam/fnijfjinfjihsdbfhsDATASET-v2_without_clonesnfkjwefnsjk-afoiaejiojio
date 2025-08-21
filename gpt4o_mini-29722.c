//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>

#define MAX_PATH_LENGTH 1024
#define BACKUP_DIR "backups"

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

void backup_file(const char *source_file) {
    char backup_file_path[MAX_PATH_LENGTH];
    snprintf(backup_file_path, sizeof(backup_file_path), "%s/%s.bak", BACKUP_DIR, source_file);
    
    FILE *source = fopen(source_file, "rb");
    if (!source) {
        perror("Failed to open source file");
        return;
    }

    FILE *backup = fopen(backup_file_path, "wb");
    if (!backup) {
        perror("Failed to create backup file");
        fclose(source);
        return;
    }

    char buffer[1024];
    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, sizeof(buffer), source)) > 0) {
        fwrite(buffer, 1, bytesRead, backup);
    }

    printf("Backup of '%s' created as '%s'\n", source_file, backup_file_path);

    fclose(source);
    fclose(backup);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file1> [file2 ...]\n", argv[0]);
        return EXIT_FAILURE;
    }

    create_backup_directory();

    for (int i = 1; i < argc; i++) {
        backup_file(argv[i]);
    }

    return EXIT_SUCCESS;
}