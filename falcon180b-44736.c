//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

void sync_files(char *source_dir, char *dest_dir) {
    DIR *src_dir = opendir(source_dir);
    DIR *dest_dir_ptr = opendir(dest_dir);
    struct dirent *dir_entry;
    char dest_file[1024];

    if (src_dir == NULL || dest_dir_ptr == NULL) {
        printf("Error opening directory\n");
        exit(1);
    }

    while ((dir_entry = readdir(src_dir))!= NULL) {
        if (strcmp(dir_entry->d_name, ".")!= 0 && strcmp(dir_entry->d_name, "..")!= 0) {
            sprintf(dest_file, "%s/%s", dest_dir, dir_entry->d_name);
            sync_file(source_dir, dest_file);
        }
    }

    closedir(src_dir);
    closedir(dest_dir_ptr);
}

void sync_file(char *source_file, char *dest_file) {
    FILE *src_file, *dest_file_ptr;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    src_file = fopen(source_file, "r");
    dest_file_ptr = fopen(dest_file, "w");

    if (src_file == NULL || dest_file_ptr == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, src_file)) > 0) {
        fwrite(buffer, 1, bytes_read, dest_file_ptr);
    }

    fclose(src_file);
    fclose(dest_file_ptr);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s source_directory destination_directory\n", argv[0]);
        exit(1);
    }

    sync_files(argv[1], argv[2]);

    return 0;
}