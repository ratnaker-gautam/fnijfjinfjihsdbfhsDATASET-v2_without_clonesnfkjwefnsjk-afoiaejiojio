//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LEN 100
#define MAX_FILE_SIZE 1000
#define MAX_NUM_FILES 100

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    int size;
} File;

File files[MAX_NUM_FILES];
int num_files;

void create_file(char* name, int size) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: Too many files.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memmove(&files[i], &files[i+1], sizeof(File) * (num_files - i - 1));
            num_files--;
            return;
        }
    }

    printf("Error: File not found.\n");
}

void rename_file(char* old_name, char* new_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void move_file(char* name, int dest_dir) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            files[i].name[dest_dir] = '\0';
            return;
        }
    }

    printf("Error: File not found.\n");
}

void copy_file(char* src_name, char* dest_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, src_name) == 0) {
            strcpy(files[num_files].name, dest_name);
            files[num_files].size = files[i].size;
            num_files++;
            return;
        }
    }

    printf("Error: File not found.\n");
}

void list_files(int dir) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (files[i].name[dir] == '/') {
            printf("%s\n", files[i].name + dir + 1);
        }
    }
}

int main() {
    create_file("test.txt", 123);
    list_files(0);

    rename_file("test.txt", "new.txt");
    list_files(0);

    move_file("new.txt", 1);
    list_files(0);
    list_files(1);

    copy_file("new.txt", "copy.txt");
    list_files(0);
    list_files(1);

    delete_file("new.txt");
    list_files(0);
    list_files(1);

    return 0;
}