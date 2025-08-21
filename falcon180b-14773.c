//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define MAX_FILE_SIZE 100000

typedef struct {
    char filename[100];
    char backup_filename[100];
    time_t timestamp;
    int file_size;
} FileInfo;

int main() {
    FILE *file_list = fopen("file_list.txt", "r");
    if (file_list == NULL) {
        printf("File list not found.\n");
        exit(1);
    }

    int file_count = 0;
    FileInfo files[MAX_FILE_SIZE];
    char line[200];

    while (fgets(line, 200, file_list)!= NULL) {
        if (file_count >= MAX_FILE_SIZE) {
            printf("Maximum file limit reached.\n");
            exit(1);
        }

        strcpy(files[file_count].filename, line);
        strcpy(files[file_count].backup_filename, "backup_");
        strcat(files[file_count].backup_filename, line);
        files[file_count].timestamp = time(NULL);
        files[file_count].file_size = 0;

        file_count++;
    }

    fclose(file_list);

    for (int i = 0; i < file_count; i++) {
        FILE *file = fopen(files[i].filename, "rb");
        if (file == NULL) {
            printf("File not found: %s\n", files[i].filename);
            continue;
        }

        FILE *backup_file = fopen(files[i].backup_filename, "wb");
        if (backup_file == NULL) {
            printf("Failed to create backup file: %s\n", files[i].backup_filename);
            fclose(file);
            continue;
        }

        char buffer[BUFFER_SIZE];
        int bytes_read;

        while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
            fwrite(buffer, 1, bytes_read, backup_file);
            files[i].file_size += bytes_read;
        }

        fclose(file);
        fclose(backup_file);
    }

    printf("Backup completed.\n");
    exit(0);
}