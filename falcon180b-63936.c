//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_CONTENT_LENGTH 1000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char content[MAX_FILE_CONTENT_LENGTH];
    time_t timestamp;
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, char* content) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    strcpy(files[num_files].content, content);
    files[num_files].timestamp = time(NULL);

    num_files++;
}

void delete_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            num_files--;

            for (int j = i; j < num_files; j++) {
                strcpy(files[j].name, files[j+1].name);
                strcpy(files[j].content, files[j+1].content);
                files[j].timestamp = files[j+1].timestamp;
            }

            break;
        }
    }
}

void rename_file(char* old_name, char* new_name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            break;
        }
    }
}

void print_files() {
    printf("Files:\n");

    for (int i = 0; i < num_files; i++) {
        printf("%s - %s\n", files[i].name, ctime(&files[i].timestamp));
    }
}

int main() {
    create_file("file1.txt", "Hello, world!");
    create_file("file2.txt", "This is a test.");
    print_files();

    rename_file("file1.txt", "new_file.txt");
    print_files();

    delete_file("new_file.txt");
    print_files();

    return 0;
}