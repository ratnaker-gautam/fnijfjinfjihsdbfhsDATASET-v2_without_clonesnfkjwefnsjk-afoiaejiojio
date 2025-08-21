//Falcon2-11B DATASET v1.0 Category: Disk space analyzer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>

// Function to calculate disk space usage
int calculateDiskSpace(const char* path) {
    struct stat s;
    if (stat(path, &s) == 0) {
        return s.st_size;
    } else {
        return -1;
    }
}

// Function to get all files in a directory
int getFiles(const char* path, int level, char** fileNames, int* numFiles) {
    DIR* dir;
    struct dirent* entry;
    if ((dir = opendir(path))!= NULL) {
        while ((entry = readdir(dir))!= NULL) {
            char* fullPath = malloc(sizeof(char) * (strlen(path) + strlen(entry->d_name) + 2));
            strcpy(fullPath, path);
            strcat(fullPath, "/");
            strcat(fullPath, entry->d_name);
            int fileSize = calculateDiskSpace(fullPath);
            if (fileSize!= -1) {
                if (level == 0) {
                    *numFiles += 1;
                } else {
                    int totalSize = 0;
                    for (int i = 0; i < *numFiles; i++) {
                        totalSize += calculateDiskSpace(fileNames[i]);
                    }
                    int percentage = (fileSize * 100) / totalSize;
                    printf("%s: %d bytes (%d%%)\n", fullPath, fileSize, percentage);
                }
                free(fullPath);
            }
        }
        closedir(dir);
    }
    return 0;
}

int main() {
    char* path = "/path/to/directory";
    char** fileNames = malloc(sizeof(char*) * 100);
    int numFiles = 0;

    getFiles(path, 1, fileNames, &numFiles);

    free(fileNames);

    return 0;
}