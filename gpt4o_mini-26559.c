//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFSIZE 1024
#define MAX_FILES 100

void display_usage(const char* prog_name) {
    printf("Usage: %s [source_file1] [source_file2] ... [source_fileN] [destination_directory]\n", prog_name);
    printf("This program backs up specified files to a designated directory.\n");
}

int copy_file(const char* src, const char* dest) {
    FILE *source, *destination;
    char buffer[BUFSIZE];
    size_t bytesRead;

    source = fopen(src, "rb");
    if (!source) {
        perror("Error opening source file");
        return -1;
    }

    destination = fopen(dest, "wb");
    if (!destination) {
        perror("Error opening destination file");
        fclose(source);
        return -1;
    }

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), source)) > 0) {
        fwrite(buffer, 1, bytesRead, destination);
    }

    fclose(source);
    fclose(destination);
    return 0;
}

void create_backup_directory(const char *dir_name) {
    struct stat st = {0};
    
    if (stat(dir_name, &st) == -1) {
        if (mkdir(dir_name, 0700) != 0) {
            perror("Error creating backup directory");
            exit(EXIT_FAILURE);
        }
        printf("Backup directory '%s' created successfully.\n", dir_name);
    } else {
        printf("Backup directory '%s' already exists.\n", dir_name);
    }
}

void backup_files(int file_count, char *files[], const char *backup_dir) {
    for (int i = 0; i < file_count; i++) {
        char dest[BUFSIZE];
        snprintf(dest, sizeof(dest), "%s/%s.bak", backup_dir, basename(files[i]));

        if (copy_file(files[i], dest) == 0) {
            printf("Successfully backed up '%s' to '%s'\n", files[i], dest);
        } else {
            printf("Failed to back up '%s'\n", files[i]);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    // Prepare file array and backup directory
    char *files[MAX_FILES];
    const char *backup_dir = argv[argc - 1];
    int file_count = argc - 2;

    // Validate file inputs
    for (int i = 1; i <= file_count; i++) {
        files[i - 1] = argv[i];
        if (access(files[i - 1], F_OK) != 0) {
            fprintf(stderr, "File '%s' does not exist.\n", files[i - 1]);
            return EXIT_FAILURE;
        }
    }

    // Create backup directory if it doesn't exist
    create_backup_directory(backup_dir);

    // Perform backup
    backup_files(file_count, files, backup_dir);

    return EXIT_SUCCESS;
}