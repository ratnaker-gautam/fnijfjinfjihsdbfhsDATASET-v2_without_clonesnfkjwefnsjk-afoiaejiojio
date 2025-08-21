//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/statvfs.h>

#define MAX_FILE_NAME_LEN 1024
#define MAX_PATH_LEN 4096

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    char path[MAX_PATH_LEN];
    unsigned long long size;
} FileInfo;

void AddDir(char* path, char* dirName) {
    char newPath[MAX_PATH_LEN];
    strcpy(newPath, path);
    strcat(newPath, dirName);
    strcat(newPath, "/");
    DIR* dir = opendir(newPath);
    if (dir == NULL) {
        printf("Error opening directory %s\n", newPath);
        return;
    }
    struct dirent* entry;
    while ((entry = readdir(dir))!= NULL) {
        if (entry->d_type == DT_DIR) {
            char newDir[MAX_FILE_NAME_LEN];
            strcpy(newDir, entry->d_name);
            AddDir(newPath, newDir);
        } else {
            FileInfo fileInfo;
            sprintf(fileInfo.path, "%s%s", newPath, entry->d_name);
            statvfs(fileInfo.path, &fileInfo.size);
            strcpy(fileInfo.name, entry->d_name);
            AddFile(fileInfo);
        }
    }
    closedir(dir);
}

void AddFile(FileInfo fileInfo) {
    printf("%-40s %10llu\n", fileInfo.name, fileInfo.size);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <directory>\n", argv[0]);
        return 1;
    }
    char path[MAX_PATH_LEN];
    strcpy(path, argv[1]);
    AddDir(path, "");
    return 0;
}