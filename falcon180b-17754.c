//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 100

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    bool modified;
} File;

File files[MAX_FILES];
int num_files = 0;

void add_file(char* name) {
    strcpy(files[num_files].name, name);
    files[num_files].modified = false;
    num_files++;
}

void remove_file(int index) {
    num_files--;
    for (int i = index; i < num_files; i++) {
        strcpy(files[i].name, files[i+1].name);
        files[i].modified = files[i+1].modified;
    }
}

void modify_file(int index) {
    files[index].modified = true;
}

void print_files() {
    for (int i = 0; i < num_files; i++) {
        printf("%s %s\n", files[i].name, files[i].modified? "modified" : "unmodified");
    }
}

int main() {
    add_file("file1.txt");
    add_file("file2.txt");
    add_file("file3.txt");

    print_files();

    modify_file(1);

    print_files();

    remove_file(2);

    print_files();

    return 0;
}