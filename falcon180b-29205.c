//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 100

struct file_info {
    char file_name[MAX_FILE_NAME_LEN];
    time_t last_modified;
};

struct file_info files[MAX_FILES];
int num_files = 0;

void add_file(char* file_name) {
    if (num_files >= MAX_FILES) {
        printf("Error: Cannot add more than %d files.\n", MAX_FILES);
        return;
    }

    strncpy(files[num_files].file_name, file_name, MAX_FILE_NAME_LEN);
    files[num_files].last_modified = time(NULL);

    num_files++;
}

void backup_files() {
    FILE* backup_file;
    char backup_file_name[MAX_FILE_NAME_LEN];

    sprintf(backup_file_name, "backup_%d.txt", time(NULL));

    backup_file = fopen(backup_file_name, "w");

    if (backup_file == NULL) {
        printf("Error: Could not create backup file.\n");
        return;
    }

    for (int i = 0; i < num_files; i++) {
        fprintf(backup_file, "%s\n", files[i].file_name);
    }

    fclose(backup_file);

    printf("Backup created: %s\n", backup_file_name);
}

int main() {
    add_file("file1.txt");
    add_file("file2.txt");
    add_file("file3.txt");

    backup_files();

    return 0;
}