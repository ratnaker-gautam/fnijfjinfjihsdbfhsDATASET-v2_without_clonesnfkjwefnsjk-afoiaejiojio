//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_PATH 1024

// Function to synchronize files between source and destination directories
void sync_files(char* src_dir, char* dest_dir) {
    DIR* src_dir_ptr = opendir(src_dir);
    if (src_dir_ptr == NULL) {
        printf("Source directory does not exist.\n");
        exit(1);
    }

    DIR* dest_dir_ptr = opendir(dest_dir);
    if (dest_dir_ptr == NULL) {
        printf("Destination directory does not exist.\n");
        closedir(src_dir_ptr);
        exit(1);
    }

    struct dirent* src_dir_ent = readdir(src_dir_ptr);
    while (src_dir_ent!= NULL) {
        char file_path[MAX_PATH];
        sprintf(file_path, "%s/%s", src_dir, src_dir_ent->d_name);

        struct stat file_stat;
        stat(file_path, &file_stat);

        // Check if file is a directory
        if (file_stat.st_mode & S_IFDIR) {
            char dest_dir_path[MAX_PATH];
            sprintf(dest_dir_path, "%s/%s", dest_dir, src_dir_ent->d_name);
            mkdir(dest_dir_path, 0777);
        } else {
            char dest_file_path[MAX_PATH];
            sprintf(dest_file_path, "%s/%s", dest_dir, src_dir_ent->d_name);

            FILE* src_file_ptr = fopen(file_path, "r");
            if (src_file_ptr == NULL) {
                printf("Error opening source file: %s\n", file_path);
                continue;
            }

            FILE* dest_file_ptr = fopen(dest_file_path, "w");
            if (dest_file_ptr == NULL) {
                printf("Error creating destination file: %s\n", dest_file_path);
                fclose(src_file_ptr);
                continue;
            }

            char buffer[1024];
            while (fgets(buffer, 1024, src_file_ptr)!= NULL) {
                fputs(buffer, dest_file_ptr);
            }

            fclose(src_file_ptr);
            fclose(dest_file_ptr);
        }

        src_dir_ent = readdir(src_dir_ptr);
    }

    closedir(src_dir_ptr);
    closedir(dest_dir_ptr);
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <source_directory> <destination_directory>\n", argv[0]);
        return 1;
    }

    sync_files(argv[1], argv[2]);

    return 0;
}