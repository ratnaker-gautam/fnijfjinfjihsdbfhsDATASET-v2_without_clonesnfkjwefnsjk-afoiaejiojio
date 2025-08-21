//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME 256
#define BLOCK_SIZE 512

typedef struct {
    char file_name[MAX_FILE_NAME];
    int block_num;
    int next;
} FileEntry;

FileEntry *root = NULL;

void add_entry(char *file_name, int block_num) {
    FileEntry *entry = (FileEntry *) malloc(sizeof(FileEntry));
    strcpy(entry->file_name, file_name);
    entry->block_num = block_num;
    entry->next = root;
    root = entry;
}

void print_entries() {
    FileEntry *entry = root;
    while (entry!= NULL) {
        printf("%s %d\n", entry->file_name, entry->block_num);
        entry = entry->next;
    }
}

int search_entry(char *file_name) {
    FileEntry *entry = root;
    while (entry!= NULL) {
        if (strcmp(entry->file_name, file_name) == 0) {
            return entry->block_num;
        }
        entry = entry->next;
    }
    return -1;
}

int main() {
    FILE *fp;
    char file_name[MAX_FILE_NAME];
    int block_num = 0;
    char buffer[BLOCK_SIZE];

    fp = fopen("example.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(buffer, BLOCK_SIZE, fp)!= NULL) {
        strcat(file_name, buffer);
        block_num++;
    }

    fclose(fp);

    add_entry(file_name, block_num);

    print_entries();

    return 0;
}