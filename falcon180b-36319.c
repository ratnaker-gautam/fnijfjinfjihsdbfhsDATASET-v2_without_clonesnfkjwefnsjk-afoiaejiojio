//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1024
#define MAX_FILE_NAME 50

typedef struct {
    char name[MAX_FILE_NAME];
    int size;
    char data[MAX_FILE_SIZE];
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

void create_file(char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: too many files.\n");
        return;
    }

    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Error: file already exists.\n");
            return;
        }
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    files[num_files].data[0] = '\0';
    num_files++;
}

void delete_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].data, 0, MAX_FILE_SIZE);
            num_files--;
            return;
        }
    }

    printf("Error: file not found.\n");
}

void write_file(char* name, char* data) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].data, data);
            return;
        }
    }

    printf("Error: file not found.\n");
}

void read_file(char* name, char* buffer) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(buffer, files[i].data);
            return;
        }
    }

    printf("Error: file not found.\n");
}

int main() {
    create_file("survival_guide.txt", 100);
    write_file("survival_guide.txt", "In a post-apocalyptic world, you must be prepared for anything. Stock up on supplies, find a safe place to stay, and always be on the lookout for danger.");
    read_file("survival_guide.txt", "buffer");
    printf("%s\n", "buffer");

    delete_file("survival_guide.txt");

    return 0;
}