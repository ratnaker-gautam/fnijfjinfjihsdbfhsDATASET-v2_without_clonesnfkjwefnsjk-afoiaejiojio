//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 50

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    int size;
    char data[MAX_FILE_NAME_LEN];
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, int size, char* data) {
    if (num_files >= MAX_FILES) {
        printf("Error: too many files\n");
        return;
    }
    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    strcpy(files[num_files].data, data);
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            num_files--;
            memset(files[i].name, 0, MAX_FILE_NAME_LEN);
            memset(files[i].data, 0, MAX_FILE_NAME_LEN);
            break;
        }
    }
}

void display_files() {
    int i;
    for (i = 0; i < num_files; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }
}

int main() {
    create_file("test.txt", 10, "Hello World!");
    create_file("test2.txt", 20, "Lorem Ipsum");
    display_files();
    delete_file("test.txt");
    display_files();
    return 0;
}