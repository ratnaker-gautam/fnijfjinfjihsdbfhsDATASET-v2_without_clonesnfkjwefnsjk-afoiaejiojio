//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_FILES 100

typedef struct {
    char name[100];
    int size;
    char *data;
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

void add_file(char *name, int size, char *data) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strncpy(files[num_files].name, name, 100);
    files[num_files].size = size;
    files[num_files].data = malloc(size);
    memcpy(files[num_files].data, data, size);

    num_files++;
}

void recover_files() {
    printf("Recovering files:\n");

    for (int i = 0; i < num_files; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
        write_file(files[i].name, files[i].data, files[i].size);
    }
}

void write_file(char *name, char *data, int size) {
    FILE *fp = fopen(name, "wb");

    if (fp == NULL) {
        printf("Error: Could not create file '%s'.\n", name);
        return;
    }

    fwrite(data, 1, size, fp);
    fclose(fp);
}

int main() {
    char buffer[BUFFER_SIZE];
    int bytes_read;
    char *data = malloc(BUFFER_SIZE);
    int size = 0;

    printf("Enter the name of the file to recover:\n");
    scanf("%s", files[0].name);

    FILE *fp = fopen(files[0].name, "rb");

    if (fp == NULL) {
        printf("Error: File not found.\n");
        return 1;
    }

    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, fp)) > 0) {
        if (size + bytes_read > BUFFER_SIZE) {
            printf("Error: File too large.\n");
            return 1;
        }

        memcpy(data + size, buffer, bytes_read);
        size += bytes_read;
    }

    fclose(fp);

    add_file(files[0].name, size, data);
    recover_files();

    free(data);

    return 0;
}