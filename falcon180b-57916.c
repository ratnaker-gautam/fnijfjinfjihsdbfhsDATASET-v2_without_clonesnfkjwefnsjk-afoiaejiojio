//Falcon-180B DATASET v1.0 Category: System administration ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>

#define BUFFER_SIZE 1024

void print_file_info(struct stat file_info) {
    printf("File size: %d bytes\n", file_info.st_size);
    printf("Permissions: %o\n", file_info.st_mode);
    printf("Last modified: %s", ctime(&file_info.st_mtime));
}

void print_directory_contents(char* directory_path) {
    DIR* dir;
    struct dirent* entry;
    dir = opendir(directory_path);
    if(dir!= NULL) {
        while((entry = readdir(dir))!= NULL) {
            printf("%s\n", entry->d_name);
        }
        closedir(dir);
    }
}

int main(int argc, char** argv) {
    if(argc < 2) {
        printf("Usage: %s <file_or_directory>\n", argv[0]);
        return 1;
    }

    char* file_or_directory = argv[1];
    struct stat file_info;

    if(stat(file_or_directory, &file_info) == -1) {
        printf("Error: %s does not exist.\n", file_or_directory);
        return 1;
    }

    if(S_ISDIR(file_info.st_mode)) {
        print_directory_contents(file_or_directory);
    } else {
        print_file_info(file_info);
    }

    return 0;
}