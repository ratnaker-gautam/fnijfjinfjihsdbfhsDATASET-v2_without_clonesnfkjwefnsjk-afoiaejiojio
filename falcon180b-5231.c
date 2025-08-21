//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILENAME_LEN 100

typedef struct {
    char filename[MAX_FILENAME_LEN];
    int size;
    time_t timestamp;
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

int add_file(char* filename, int size, time_t timestamp) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return -1;
    }

    strncpy(files[num_files].filename, filename, MAX_FILENAME_LEN);
    files[num_files].size = size;
    files[num_files].timestamp = timestamp;

    num_files++;

    return 0;
}

int backup_file(char* filename) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].filename, filename) == 0) {
            printf("File already backed up: %s\n", filename);
            return 0;
        }
    }

    add_file(filename, 0, time(NULL));
    printf("File backed up: %s\n", filename);

    return 0;
}

int restore_file(char* filename) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].filename, filename) == 0) {
            printf("File restored: %s\n", filename);
            return 0;
        }
    }

    printf("File not found: %s\n", filename);
    return -1;
}

int list_files() {
    printf("List of backed up files:\n");

    for (int i = 0; i < num_files; i++) {
        printf("%s (%d bytes) - %s\n", files[i].filename, files[i].size, ctime(&files[i].timestamp));
    }

    return 0;
}

int main() {
    add_file("test.txt", 10, time(NULL));
    backup_file("test.txt");
    restore_file("test.txt");
    list_files();

    return 0;
}