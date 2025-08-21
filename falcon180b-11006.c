//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 30
#define MAX_FILE_CONTENT_LEN 1000

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    char content[MAX_FILE_CONTENT_LEN];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char* name, char* content) {
    if (num_files == MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    int i = 0;
    while (i < num_files && strcmp(files[i].name, name)!= 0) {
        i++;
    }

    if (i == num_files) {
        strcpy(files[num_files].name, name);
        strcpy(files[num_files].content, content);
        num_files++;
    } else {
        printf("Error: File already exists.\n");
    }
}

void read_file(char* name) {
    int i = 0;
    while (i < num_files && strcmp(files[i].name, name)!= 0) {
        i++;
    }

    if (i == num_files) {
        printf("Error: File not found.\n");
    } else {
        printf("File content:\n%s\n", files[i].content);
    }
}

void delete_file(char* name) {
    int i = 0;
    while (i < num_files && strcmp(files[i].name, name)!= 0) {
        i++;
    }

    if (i == num_files) {
        printf("Error: File not found.\n");
    } else {
        memset(files[i].name, 0, MAX_FILE_NAME_LEN);
        memset(files[i].content, 0, MAX_FILE_CONTENT_LEN);
        num_files--;
    }
}

int main() {
    create_file("love.txt", "Roses are red,\nViolets are blue,\nSugar is sweet,\nAnd so are you. ");
    create_file("heart.txt", "My heart beats for you,\nWith every breath I take,\nEvery moment we share,\nIs like a beautiful lake. ");
    read_file("love.txt");
    read_file("heart.txt");
    delete_file("love.txt");
    read_file("love.txt");
    return 0;
}