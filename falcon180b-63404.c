//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_SIZE 50
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_SIZE];
    char content[MAX_FILE_SIZE];
    int size;
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = 0;
    num_files++;
}

void write_to_file(char* name, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcat(files[i].content, content);
            files[i].size += strlen(content);
            break;
        }
    }
}

void read_from_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("%s", files[i].content);
            break;
        }
    }
}

int main() {
    create_file("journal.txt");
    write_to_file("journal.txt", "Day 1: The world has ended.\n");
    write_to_file("journal.txt", "Day 2: I scavenged for food and water.\n");
    write_to_file("journal.txt", "Day 3: I found a group of survivors.\n");
    read_from_file("journal.txt");

    return 0;
}