//Falcon2-11B DATASET v1.0 Category: File Synchronizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

void createFileSynchronizer(char* srcDir, char* dstDir) {
    DIR* srcDirPtr = opendir(srcDir);
    if (srcDirPtr == NULL) {
        printf("Error: Unable to open source directory.\n");
        return;
    }

    DIR* dstDirPtr = opendir(dstDir);
    if (dstDirPtr == NULL) {
        printf("Error: Unable to open destination directory.\n");
        closedir(srcDirPtr);
        return;
    }

    struct dirent* entry;
    while ((entry = readdir(srcDirPtr))!= NULL) {
        char srcFilePath[1024];
        char dstFilePath[1024];
        strcpy(srcFilePath, srcDir);
        strcat(srcFilePath, "/");
        strcat(srcFilePath, entry->d_name);

        strcpy(dstFilePath, dstDir);
        strcat(dstFilePath, "/");
        strcat(dstFilePath, entry->d_name);

        if (entry->d_type == DT_DIR) {
            if (entry->d_name[0]!= '.') {
                createFileSynchronizer(srcFilePath, dstFilePath);
            }
        }
        else {
            if (entry->d_name[0]!= '.') {
                FILE* srcFile = fopen(srcFilePath, "rb");
                if (srcFile == NULL) {
                    printf("Error: Unable to open source file.\n");
                    continue;
                }

                FILE* dstFile = fopen(dstFilePath, "wb");
                if (dstFile == NULL) {
                    printf("Error: Unable to open destination file.\n");
                    fclose(srcFile);
                    continue;
                }

                fseek(srcFile, 0, SEEK_END);
                long srcSize = ftell(srcFile);
                fseek(srcFile, 0, SEEK_SET);

                fwrite(srcFile, srcSize, 1, dstFile);
                fclose(srcFile);
                fclose(dstFile);
            }
        }
    }

    closedir(srcDirPtr);
    closedir(dstDirPtr);
}

int main() {
    char* srcDir = "/path/to/source/directory";
    char* dstDir = "/path/to/destination/directory";
    createFileSynchronizer(srcDir, dstDir);
    return 0;
}