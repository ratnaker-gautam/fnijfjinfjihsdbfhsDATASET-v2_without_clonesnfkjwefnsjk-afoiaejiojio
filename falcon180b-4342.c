//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_SIZE 1000000
#define MAX_FILES 100

typedef struct {
    char filename[100];
    char backup_filename[100];
    time_t timestamp;
    int size;
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

void add_file(char* filename) {
    if (num_files == MAX_FILES) {
        printf("Error: maximum number of files reached.\n");
        exit(1);
    }

    strcpy(files[num_files].filename, filename);
    strcpy(files[num_files].backup_filename, "backup_");
    strcat(files[num_files].backup_filename, filename);
    strcat(files[num_files].backup_filename, ".bak");
    files[num_files].timestamp = time(NULL);
    files[num_files].size = 0;

    num_files++;
}

void backup_files() {
    for (int i = 0; i < num_files; i++) {
        if (files[i].size!= files[i].timestamp) {
            printf("Backing up %s...\n", files[i].filename);

            FILE* backup_file = fopen(files[i].backup_filename, "wb");
            if (backup_file == NULL) {
                printf("Error: could not create backup file.\n");
                exit(1);
            }

            FILE* input_file = fopen(files[i].filename, "rb");
            if (input_file == NULL) {
                printf("Error: could not open input file.\n");
                exit(1);
            }

            char buffer[MAX_FILE_SIZE];
            int bytes_read;

            while ((bytes_read = fread(buffer, 1, MAX_FILE_SIZE, input_file)) > 0) {
                fwrite(buffer, 1, bytes_read, backup_file);
            }

            fclose(input_file);
            fclose(backup_file);

            files[i].size = files[i].timestamp;
        }
    }

    printf("Backup complete.\n");
}

int main() {
    add_file("example.txt");
    add_file("example2.txt");

    printf("Starting backup...\n");
    backup_files();

    return 0;
}