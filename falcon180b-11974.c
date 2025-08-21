//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_FILES 100

typedef struct {
    char name[100];
    int size;
    char path[100];
} FILE_INFO;

FILE_INFO files[MAX_FILES];
int num_files = 0;

void add_file(char *name, int size, char *path) {
    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    strcpy(files[num_files].path, path);
    num_files++;
}

void backup_files() {
    char backup_path[100];
    strcpy(backup_path, "backup/");
    mkdir(backup_path, 0777);

    for (int i = 0; i < num_files; i++) {
        char source_path[100];
        strcpy(source_path, files[i].path);
        strcat(source_path, files[i].name);

        char dest_path[200];
        strcpy(dest_path, backup_path);
        strcat(dest_path, files[i].name);

        FILE *src = fopen(source_path, "rb");
        FILE *dest = fopen(dest_path, "wb");

        if (src == NULL || dest == NULL) {
            printf("Error backing up file: %s\n", source_path);
            continue;
        }

        char buffer[BUFFER_SIZE];
        int bytes_read;

        while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, src)) > 0) {
            fwrite(buffer, 1, bytes_read, dest);
        }

        fclose(src);
        fclose(dest);

        printf("Backed up file: %s\n", source_path);
    }
}

int main() {
    add_file("file1.txt", 1024, "/home/user/documents/");
    add_file("file2.jpg", 2048, "/home/user/pictures/");
    add_file("file3.mp3", 4096, "/home/user/music/");

    backup_files();

    return 0;
}