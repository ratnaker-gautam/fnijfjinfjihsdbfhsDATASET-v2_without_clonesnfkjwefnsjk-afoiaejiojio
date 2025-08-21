//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_CONTENT_LENGTH 500

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char content[MAX_FILE_CONTENT_LENGTH];
    int size;
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char* name, char* content) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files. ");
        return;
    }

    File* file = &files[num_files];
    strcpy(file->name, name);
    strcpy(file->content, content);
    file->size = strlen(file->content);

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
            printf("%s\n", files[i].content);
            break;
        }
    }
}

int main() {
    create_file("knight.txt", "Sir Lancelot rides a white horse.");
    create_file("castle.txt", "The castle of Camelot is where King Arthur reigns.");
    create_file("roundtable.txt", "The Knights of the Round Table gather here.");

    list_files();

    read_file("knight.txt");

    delete_file("knight.txt");

    list_files();

    return 0;
}