//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000
#define BLOCK_SIZE 512

typedef struct {
    char filename[100];
    int size;
    char data[MAX_FILE_SIZE];
} File;

void create_file(File *file, char *filename, int size) {
    strcpy(file->filename, filename);
    file->size = size;
    for (int i = 0; i < size; i++) {
        file->data[i] = 'a';
    }
}

void write_file(File *file) {
    FILE *fp = fopen(file->filename, "wb");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", file->filename);
        exit(1);
    }
    fwrite(file->data, file->size, 1, fp);
    fclose(fp);
}

void read_file(File *file) {
    FILE *fp = fopen(file->filename, "rb");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", file->filename);
        exit(1);
    }
    fseek(fp, 0, SEEK_END);
    int size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    fread(file->data, size, 1, fp);
    fclose(fp);
    file->size = size;
}

void delete_file(char *filename) {
    remove(filename);
}

int main() {
    File file1, file2;
    char *filename1 = "file1.txt";
    int size1 = 100;
    char *filename2 = "file2.txt";
    int size2 = 200;

    create_file(&file1, filename1, size1);
    write_file(&file1);

    create_file(&file2, filename2, size2);
    write_file(&file2);

    printf("Deleting file '%s'\n", filename1);
    delete_file(filename1);

    printf("Reading file '%s'\n", filename2);
    read_file(&file2);

    printf("File '%s' contents:\n", filename2);
    for (int i = 0; i < file2.size; i++) {
        printf("%c", file2.data[i]);
    }
    printf("\n");

    return 0;
}