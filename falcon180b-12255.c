//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define MAX_FILE_NAME_SIZE 100
#define MAX_NUM_FILES 100

typedef struct {
    char file_name[MAX_FILE_NAME_SIZE];
    int file_size;
    char *contents;
} File;

File files[MAX_NUM_FILES];
int num_files = 0;

void create_file(char *file_name, int file_size) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: too many files.\n");
        return;
    }

    strncpy(files[num_files].file_name, file_name, MAX_FILE_NAME_SIZE);
    files[num_files].file_size = file_size;
    files[num_files].contents = (char *) malloc(file_size);

    printf("File %s created with size %d.\n", files[num_files].file_name, files[num_files].file_size);

    num_files++;
}

void delete_file(char *file_name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            free(files[i].contents);
            printf("File %s deleted.\n", files[i].file_name);

            num_files--;
            break;
        }
    }
}

void read_file(char *file_name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            printf("Contents of file %s:\n", files[i].file_name);
            printf("%s", files[i].contents);

            break;
        }
    }
}

void write_file(char *file_name, char *contents) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            strncpy(files[i].contents, contents, files[i].file_size);

            printf("File %s updated.\n", files[i].file_name);

            break;
        }
    }
}

int main() {
    create_file("test.txt", 50);
    create_file("test2.txt", 100);

    read_file("test.txt");

    write_file("test.txt", "Hello, world!");

    read_file("test.txt");

    delete_file("test.txt");

    return 0;
}