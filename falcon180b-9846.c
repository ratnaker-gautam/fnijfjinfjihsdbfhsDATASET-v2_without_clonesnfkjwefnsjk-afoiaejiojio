//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_CONTENT_LENGTH 1000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char content[MAX_FILE_CONTENT_LENGTH];
    int size;
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, char* content) {
    strcpy(files[num_files].name, name);
    strcpy(files[num_files].content, content);
    files[num_files].size = strlen(content);
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            num_files--;
            break;
        }
    }
}

void rename_file(char* old_name, char* new_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            break;
        }
    }
}

void print_files() {
    int i;
    for (i = 0; i < num_files; i++) {
        printf("Name: %s\nSize: %d\nContent: %s\n\n", files[i].name, files[i].size, files[i].content);
    }
}

int main() {
    create_file("kingdom_laws.txt", "All hail the king!");
    create_file("castle_blueprints.txt", "Build a fortress fit for a king!");
    print_files();

    rename_file("kingdom_laws.txt", "royal_decrees.txt");
    print_files();

    delete_file("castle_blueprints.txt");
    print_files();

    return 0;
}