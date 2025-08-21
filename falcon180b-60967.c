//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_NUM_FILES 100
#define MAX_FILE_NAME_SIZE 256

typedef struct {
    char name[MAX_FILE_NAME_SIZE];
    FILE *fp;
} file_t;

int open_file(file_t *file, const char *filename) {
    file->fp = fopen(filename, "r");
    if (file->fp == NULL) {
        printf("Error opening file %s\n", filename);
        return 1;
    }
    return 0;
}

int close_file(file_t *file) {
    if (fclose(file->fp)!= 0) {
        printf("Error closing file\n");
        return 1;
    }
    return 0;
}

int read_line(file_t *file, char *line) {
    if (fgets(line, MAX_LINE_SIZE, file->fp) == NULL) {
        printf("Error reading line from file\n");
        return 1;
    }
    return 0;
}

int write_line(file_t *file, const char *line) {
    if (fprintf(file->fp, "%s", line) < 0) {
        printf("Error writing line to file\n");
        return 1;
    }
    return 0;
}

int backup_file(const char *filename, const char *backup_dir) {
    char backup_filename[MAX_FILE_NAME_SIZE];
    sprintf(backup_filename, "%s/%s", backup_dir, filename);

    file_t backup_file;
    if (open_file(&backup_file, backup_filename)!= 0) {
        return 1;
    }

    file_t input_file;
    if (open_file(&input_file, filename)!= 0) {
        close_file(&backup_file);
        return 1;
    }

    char line[MAX_LINE_SIZE];
    while (read_line(&input_file, line) == 0) {
        write_line(&backup_file, line);
    }

    close_file(&input_file);
    close_file(&backup_file);

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        printf("Usage: %s <filename> <backup_dir>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];
    const char *backup_dir = argv[2];

    if (backup_file(filename, backup_dir)!= 0) {
        return 1;
    }

    printf("File backed up successfully\n");
    return 0;
}