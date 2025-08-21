//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME];
    int size;
    time_t timestamp;
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, int size) {
    File* new_file = &files[num_files];
    strcpy(new_file->name, name);
    new_file->size = size;
    new_file->timestamp = time(NULL);
    num_files++;
}

void delete_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            num_files--;
            memmove(&files[i], &files[i+1], (num_files - i) * sizeof(File));
            break;
        }
    }
}

void rename_file(char* old_name, char* new_name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            break;
        }
    }
}

void move_file(char* name, char* dest_dir) {
    char dest_path[MAX_FILE_NAME];
    strcpy(dest_path, dest_dir);
    strcat(dest_path, "/");
    strcat(dest_path, name);
    rename_file(name, dest_path);
}

void copy_file(char* name, char* dest_dir) {
    char dest_path[MAX_FILE_NAME];
    strcpy(dest_path, dest_dir);
    strcat(dest_path, "/");
    strcat(dest_path, name);
    create_file(dest_path, files[get_file_index(name)].size);
}

int get_file_index(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void list_files() {
    printf("Name\tSize\tTimestamp\n");
    for (int i = 0; i < num_files; i++) {
        printf("%s\t%d\t%s\n", files[i].name, files[i].size, ctime(&files[i].timestamp));
    }
}

int main() {
    create_file("test.txt", 100);
    list_files();

    rename_file("test.txt", "new_file.txt");
    list_files();

    copy_file("new_file.txt", "backup/");
    list_files();

    delete_file("new_file.txt");
    list_files();

    return 0;
}