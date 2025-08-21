//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int creation_time;
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: File system is full.\n");
        return;
    }

    strncpy(files[num_files].name, name, MAX_FILE_NAME_LENGTH);
    files[num_files].size = size;
    files[num_files].creation_time = time(NULL);

    num_files++;
}

void delete_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            num_files--;
            printf("File '%s' deleted.\n", name);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void list_files() {
    int i;

    printf("Files:\n");
    for (i = 0; i < num_files; i++) {
        printf("%s (%d bytes) created at %s\n", files[i].name, files[i].size, ctime(&files[i].creation_time));
    }
}

int main() {
    srand(time(NULL));

    create_file("hello.txt", 42);
    create_file("world.txt", 1337);

    list_files();

    delete_file("hello.txt");

    list_files();

    return 0;
}