//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: grateful
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} FILE_RECORD;

void read_file(FILE *fp, FILE_RECORD *files) {
    int i = 0;
    while (fread(&files[i], sizeof(FILE_RECORD), 1, fp) == 1) {
        i++;
    }
}

void write_file(FILE *fp, FILE_RECORD *files, int num_files) {
    for (int i = 0; i < num_files; i++) {
        fwrite(&files[i], sizeof(FILE_RECORD), 1, fp);
    }
}

int main() {
    FILE *fp;
    FILE_RECORD files[MAX_FILE_NAME_LENGTH];
    int num_files = 0;

    fp = fopen("file.dat", "rb");
    if (!fp) {
        printf("Error opening file.\n");
        exit(1);
    }

    read_file(fp, files);
    fclose(fp);

    fp = fopen("file.dat", "wb");
    if (!fp) {
        printf("Error creating file.\n");
        exit(1);
    }

    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, "deleted_file.txt") == 0) {
            printf("Recovering deleted file: %s\n", files[i].name);
            files[i].size = 0;
            strcpy(files[i].data, "This file has been recovered.");
        }
    }

    write_file(fp, files, num_files);
    fclose(fp);

    printf("Data recovery complete.\n");
    return 0;
}