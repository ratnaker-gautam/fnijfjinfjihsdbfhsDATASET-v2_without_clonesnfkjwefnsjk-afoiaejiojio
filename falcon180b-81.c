//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 1000

typedef struct {
    char name[32];
    int size;
    char content[1024];
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, int size, char* content) {
    strncpy(files[num_files].name, name, 31);
    files[num_files].size = size;
    strncpy(files[num_files].content, content, 1023);
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            num_files--;
            break;
        }
    }
}

void list_files() {
    int i;
    for (i = 0; i < num_files; i++) {
        printf("%s %d bytes\n", files[i].name, files[i].size);
    }
}

void read_file(char* name, char* buffer) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strncpy(buffer, files[i].content, files[i].size);
            break;
        }
    }
}

void write_file(char* name, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strncpy(files[i].content, content, 1023);
            break;
        }
    }
}

int main() {
    create_file("test.txt", 10, "Hello, world!");
    list_files();
    read_file("test.txt", "buffer");
    printf("%s\n", "buffer");
    write_file("test.txt", "Hello, Donald!");
    list_files();
    delete_file("test.txt");
    list_files();
    return 0;
}