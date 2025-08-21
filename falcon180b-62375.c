//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50
#define MAX_FILE_SIZE 1024

typedef struct {
    char file_name[MAX_FILE_NAME];
    char file_content[MAX_FILE_SIZE];
    int file_size;
} File;

File file_system[MAX_FILES];
int num_files = 0;

void create_file(char* file_name, char* file_content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].file_size == 0) {
            strcpy(file_system[i].file_name, file_name);
            strcpy(file_system[i].file_content, file_content);
            file_system[i].file_size = strlen(file_content);
            num_files++;
            break;
        }
    }
}

void delete_file(char* file_name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(file_system[i].file_name, file_name) == 0) {
            file_system[i].file_size = 0;
            num_files--;
            break;
        }
    }
}

void read_file(char* file_name, char* buffer) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(file_system[i].file_name, file_name) == 0) {
            strcpy(buffer, file_system[i].file_content);
            break;
        }
    }
}

void write_file(char* file_name, char* file_content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(file_system[i].file_name, file_name) == 0) {
            strcpy(file_system[i].file_content, file_content);
            file_system[i].file_size = strlen(file_content);
            break;
        }
    }
}

void surrealist_fs() {
    create_file("manifesto.txt", "A surrealist manifesto is a public declaration of the principles of surrealism. ");
    create_file("dream.log", "Last night I dreamt of a thousand suns setting over a deserted beach. ");
    read_file("manifesto.txt", "buffer");
    printf("%s\n", "buffer");
    write_file("dream.log", "A single star appeared in the sky, growing brighter and brighter until it exploded into a million pieces. ");
    delete_file("manifesto.txt");
}

int main() {
    surrealist_fs();
    return 0;
}