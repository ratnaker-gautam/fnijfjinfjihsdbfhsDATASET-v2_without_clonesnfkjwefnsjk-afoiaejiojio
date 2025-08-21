//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_NAME_CHARS 10

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char file_path[MAX_FILE_NAME_CHARS + 1];
} File;

void create_file(File *file, const char *file_name, const char *file_path) {
    strcpy(file->file_name, file_name);
    strcpy(file->file_path, file_path);
}

void copy_file(File *source, File *destination) {
    char buffer[MAX_FILE_NAME_CHARS + 1];
    strcpy(buffer, source->file_name);

    char *source_path = strcat(source->file_path, buffer);
    char *destination_path = strcat(destination->file_path, buffer);

    FILE *source_file = fopen(source_path, "r");
    FILE *destination_file = fopen(destination_path, "w");

    if (source_file == NULL || destination_file == NULL) {
        printf("Error: Failed to open files.\n");
        return;
    }

    char line[MAX_FILE_NAME_CHARS + 1];
    while (fgets(line, sizeof(line), source_file)) {
        fputs(line, destination_file);
    }

    fclose(source_file);
    fclose(destination_file);
}

void print_file_list(File *files, int num_files) {
    for (int i = 0; i < num_files; i++) {
        printf("%s\n", files[i].file_name);
    }
}

int main() {
    File source[3];
    create_file(source, "file1.txt", "./files");
    create_file(source + 1, "file2.txt", "./files");
    create_file(source + 2, "file3.txt", "./files");

    File destination[3];
    create_file(destination, "destination1.txt", "./backup_files");
    create_file(destination + 1, "destination2.txt", "./backup_files");
    create_file(destination + 2, "destination3.txt", "./backup_files");

    for (int i = 0; i < 3; i++) {
        copy_file(source + i, destination + i);
    }

    print_file_list(source, 3);
    print_file_list(destination, 3);

    return 0;
}