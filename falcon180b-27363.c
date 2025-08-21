//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define MAX_FILE_NAME_LENGTH 20
#define MAX_NUM_FILES 100

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    int file_size;
    int file_type;
} file_t;

file_t files[MAX_NUM_FILES];
int num_files = 0;

void create_file(char* file_name, int file_size, int file_type) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }
    strcpy(files[num_files].file_name, file_name);
    files[num_files].file_size = file_size;
    files[num_files].file_type = file_type;
    num_files++;
}

void delete_file(char* file_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            num_files--;
            memmove(&files[i], &files[i+1], sizeof(file_t) * (num_files - i - 1));
            break;
        }
    }
}

void rename_file(char* old_name, char* new_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, old_name) == 0) {
            strcpy(files[i].file_name, new_name);
            break;
        }
    }
}

void list_files() {
    int i;
    for (i = 0; i < num_files; i++) {
        printf("%s %d bytes %s\n", files[i].file_name, files[i].file_size, (files[i].file_type == 0)? "Text" : "Binary");
    }
}

int main() {
    create_file("test.txt", 10, 0);
    create_file("test2.bin", 20, 1);
    list_files();
    rename_file("test.txt", "test3.txt");
    list_files();
    delete_file("test3.txt");
    list_files();
    return 0;
}