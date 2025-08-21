//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 256
#define MAX_BUFFER_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME];
    time_t timestamp;
    size_t size;
} file_info;

file_info files[MAX_FILES];
int num_files = 0;

void add_file(char *name, time_t timestamp, size_t size) {
    if (num_files >= MAX_FILES) {
        fprintf(stderr, "Error: too many files\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].timestamp = timestamp;
    files[num_files].size = size;
    num_files++;
}

void print_files() {
    for (int i = 0; i < num_files; i++) {
        printf("%s %ld %ld\n", files[i].name, files[i].timestamp, files[i].size);
    }
}

void backup_files(char *backup_dir) {
    for (int i = 0; i < num_files; i++) {
        FILE *fp = fopen(files[i].name, "rb");
        if (fp == NULL) {
            fprintf(stderr, "Error: could not open file %s\n", files[i].name);
            continue;
        }

        char backup_file[MAX_FILE_NAME];
        sprintf(backup_file, "%s/%s.%ld", backup_dir, files[i].name, files[i].timestamp);

        FILE *fp2 = fopen(backup_file, "wb");
        if (fp2 == NULL) {
            fprintf(stderr, "Error: could not open backup file %s\n", backup_file);
            fclose(fp);
            continue;
        }

        char buffer[MAX_BUFFER_SIZE];
        size_t bytes_read;
        while ((bytes_read = fread(buffer, 1, MAX_BUFFER_SIZE, fp)) > 0) {
            fwrite(buffer, 1, bytes_read, fp2);
        }

        fclose(fp);
        fclose(fp2);
    }
}

int main() {
    // Add some files to the backup system
    add_file("file1.txt", time(NULL), 1024);
    add_file("file2.txt", time(NULL), 2048);
    add_file("file3.txt", time(NULL), 4096);

    // Print the files in the backup system
    print_files();

    // Backup the files to a specified directory
    backup_files("backup");

    return 0;
}