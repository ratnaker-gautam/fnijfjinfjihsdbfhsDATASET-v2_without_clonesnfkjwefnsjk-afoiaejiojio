//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 255
#define MAX_PATH_LENGTH 255

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char path[MAX_PATH_LENGTH];
    time_t last_modified;
} File;

File files[MAX_FILES];
int num_files = 0;

void add_file(char *name, char *path, time_t last_modified) {
    if (num_files >= MAX_FILES) {
        printf("Error: too many files.\n");
        return;
    }
    strcpy(files[num_files].name, name);
    strcpy(files[num_files].path, path);
    files[num_files].last_modified = last_modified;
    num_files++;
}

void print_files() {
    for (int i = 0; i < num_files; i++) {
        printf("%s (%s) - %s\n", files[i].name, files[i].path, ctime(&files[i].last_modified));
    }
}

void backup_files(char *dest_path) {
    for (int i = 0; i < num_files; i++) {
        char dest_file_path[MAX_PATH_LENGTH];
        sprintf(dest_file_path, "%s/%s", dest_path, files[i].name);
        FILE *src_file = fopen(files[i].path, "rb");
        if (src_file == NULL) {
            printf("Error: cannot open source file %s.\n", files[i].path);
            continue;
        }
        FILE *dest_file = fopen(dest_file_path, "wb");
        if (dest_file == NULL) {
            printf("Error: cannot open destination file %s.\n", dest_file_path);
            fclose(src_file);
            continue;
        }
        char buffer[4096];
        size_t read_size;
        while ((read_size = fread(buffer, 1, sizeof(buffer), src_file)) > 0) {
            fwrite(buffer, 1, read_size, dest_file);
        }
        fclose(src_file);
        fclose(dest_file);
    }
}

int main() {
    // Add some files to the backup system.
    add_file("file1.txt", "/home/user/Documents/file1.txt", time(NULL));
    add_file("file2.txt", "/home/user/Documents/file2.txt", time(NULL));
    add_file("file3.txt", "/home/user/Documents/file3.txt", time(NULL));

    // Print the list of files.
    print_files();

    // Backup the files to a destination path.
    backup_files("/backup");

    return 0;
}