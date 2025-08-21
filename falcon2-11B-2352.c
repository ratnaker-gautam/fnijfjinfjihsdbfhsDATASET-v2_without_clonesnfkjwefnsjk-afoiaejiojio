//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILENAME_LENGTH 100
#define MAX_FILE_SIZE 1000

typedef struct {
    char filename[MAX_FILENAME_LENGTH];
    int filesize;
} File;

File files[MAX_FILE_SIZE];
int file_count = 0;

void create_file(const char* filename, int filesize) {
    if (file_count >= MAX_FILE_SIZE) {
        printf("File system is full, cannot create new file.\n");
        return;
    }

    File new_file;
    strncpy(new_file.filename, filename, MAX_FILENAME_LENGTH);
    new_file.filesize = filesize;

    files[file_count] = new_file;
    file_count++;

    printf("Created file: %s with size %d bytes.\n", filename, filesize);
}

void delete_file(const char* filename) {
    int index = -1;

    for (int i = 0; i < file_count; i++) {
        if (strcmp(files[i].filename, filename) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("File not found.\n");
        return;
    }

    for (int i = index; i < file_count - 1; i++) {
        files[i] = files[i + 1];
    }
    file_count--;

    printf("Deleted file: %s.\n", filename);
}

void display_files() {
    printf("File system:\n");
    for (int i = 0; i < file_count; i++) {
        printf("Filename: %s, Size: %d bytes\n", files[i].filename, files[i].filesize);
    }
}

int main() {
    char filename1[MAX_FILENAME_LENGTH];
    int filesize1 = 1024;

    char filename2[MAX_FILENAME_LENGTH];
    int filesize2 = 2048;

    create_file(filename1, filesize1);
    create_file(filename2, filesize2);

    delete_file(filename1);

    display_files();

    return 0;
}