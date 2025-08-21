//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 20
#define MAX_FILE_SIZE 100

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
} file_t;

file_t files[MAX_FILES];

int num_files = 0;

void create_file(char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;

    printf("File '%s' created.\n", name);
    num_files++;
}

void delete_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File '%s' deleted.\n", name);
            num_files--;
            break;
        }
    }
}

void list_files() {
    printf("Files:\n");
    int i;
    for (i = 0; i < num_files; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }
}

void read_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File '%s' contents:\n%s\n", name, files[i].content);
            break;
        }
    }
}

void write_file(char* name, char* content) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);
            printf("File '%s' updated.\n", name);
            break;
        }
    }
}

int main() {
    create_file("survival_guide.txt", 50);
    create_file("supplies_list.txt", 30);
    list_files();
    read_file("survival_guide.txt");
    write_file("supplies_list.txt", "Ammo, Food, Water");
    list_files();
    delete_file("supplies_list.txt");
    list_files();

    return 0;
}