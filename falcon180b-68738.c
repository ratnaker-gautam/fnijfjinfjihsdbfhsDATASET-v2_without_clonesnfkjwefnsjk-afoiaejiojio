//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 64
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} File;

int main() {
    File root;
    strcpy(root.name, "root");
    root.size = 0;
    strcpy(root.data, "");

    // Create a file
    File file;
    strcpy(file.name, "file.txt");
    file.size = 10;
    strcpy(file.data, "Hello, world!");

    // Add the file to the root directory
    int i = 0;
    while (i < MAX_FILE_NAME_LENGTH && root.name[i]!= '\0') {
        i++;
    }
    strcpy(&root.name[i], file.name);
    root.size += file.size;

    // Save the root directory to a file
    FILE *fp = fopen("root.dir", "w");
    if (fp == NULL) {
        printf("Error: could not create file.\n");
        exit(1);
    }
    fwrite(&root, sizeof(File), 1, fp);
    fclose(fp);

    // Load the root directory from the file
    fp = fopen("root.dir", "r");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }
    fread(&root, sizeof(File), 1, fp);
    fclose(fp);

    // List the contents of the root directory
    printf("Contents of root directory:\n");
    for (i = 0; i < MAX_FILE_NAME_LENGTH && root.name[i]!= '\0'; i++) {
        printf("%c", root.name[i]);
    }
    printf("\n");

    // Open the file
    File *f = &root;
    while (f->name[0]!= '\0') {
        if (strcmp(f->name, file.name) == 0) {
            break;
        }
        f = (File *)((char *)f + f->size);
    }
    printf("File contents:\n%s\n", f->data);

    return 0;
}