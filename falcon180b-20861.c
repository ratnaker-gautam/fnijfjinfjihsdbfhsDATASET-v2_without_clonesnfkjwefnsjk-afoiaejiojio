//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 20
#define MAX_FILE_SIZE 1000

typedef struct {
    char filename[MAX_FILENAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

void create_file(char *filename, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: maximum number of files reached\n");
        return;
    }

    strcpy(files[num_files].filename, filename);
    files[num_files].size = size;
    memset(files[num_files].data, 0, MAX_FILE_SIZE);
    num_files++;

    printf("File '%s' created\n", filename);
}

void write_to_file(char *filename, int offset, char *data, int size) {
    int i;
    for (i = 0; i < size; i++) {
        if (offset + i >= files[0].size) {
            printf("Error: file too small\n");
            return;
        }
        files[0].data[offset + i] = data[i];
    }

    printf("Data written to file '%s'\n", filename);
}

void read_from_file(char *filename, int offset, int size) {
    int i;
    for (i = 0; i < size; i++) {
        if (offset + i >= files[0].size) {
            printf("Error: file too small\n");
            return;
        }
        printf("%c", files[0].data[offset + i]);
    }

    printf("\n");
}

void delete_file(char *filename) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].filename, filename) == 0) {
            memset(files[i].data, 0, MAX_FILE_SIZE);
            num_files--;
            printf("File '%s' deleted\n", filename);
            return;
        }
    }

    printf("File not found\n");
}

int main() {
    create_file("test.txt", 10);

    write_to_file("test.txt", 0, "Hello, world!", 13);

    read_from_file("test.txt", 0, 13);

    delete_file("test.txt");

    return 0;
}