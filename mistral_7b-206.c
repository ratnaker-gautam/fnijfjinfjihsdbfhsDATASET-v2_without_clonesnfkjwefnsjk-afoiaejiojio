//MISTRAL-7B DATASET v1.0 Category: File Backup System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

void backup_file(char *file_path) {
    char backup_file_path[100];
    int source_file, backup_file;
    struct stat file_stat;
    char *buffer;
    size_t bytes_read;

    if (stat(file_path, &file_stat) < 0) {
        perror("Error opening file for backup:");
        return;
    }

    snprintf(backup_file_path, sizeof(backup_file_path), "%s.bak", file_path);

    source_file = open(file_path, O_RDONLY);
    if (source_file < 0) {
        perror("Error opening source file:");
        return;
    }

    backup_file = open(backup_file_path, O_WRONLY | O_CREAT | O_TRUNC, file_stat.st_mode);
    if (backup_file < 0) {
        perror("Error creating backup file:");
        close(source_file);
        return;
    }

    buffer = malloc(file_stat.st_size);
    if (buffer == NULL) {
        perror("Error allocating memory for buffer:");
        close(source_file);
        close(backup_file);
        return;
    }

    bytes_read = read(source_file, buffer, file_stat.st_size);
    if (bytes_read < 0) {
        perror("Error reading file:");
        free(buffer);
        close(source_file);
        close(backup_file);
        return;
    }

    write(backup_file, buffer, bytes_read);

    printf("File '%s' backed up successfully to '%s'\n", file_path, backup_file_path);

    free(buffer);
    close(source_file);
    close(backup_file);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    backup_file(argv[1]);
    return 0;
}