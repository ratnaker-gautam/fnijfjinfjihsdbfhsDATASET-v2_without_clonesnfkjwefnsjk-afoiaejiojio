//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_FILE_NAME_LEN 256
#define MAX_PATH_LEN 1024
#define MAX_VIRUS_NAMES 10

// Function to check if a file name matches any of the virus names
int isVirus(char *fileName, char *virusNames[], int numViruses) {
    int i;
    for (i = 0; i < numViruses; i++) {
        if (strcmp(fileName, virusNames[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to scan a directory recursively
void scanDirectory(char *path, char *virusNames[], int numViruses) {
    DIR *dir;
    struct dirent *ent;
    dir = opendir(path);
    if (dir!= NULL) {
        while ((ent = readdir(dir))!= NULL) {
            char filePath[MAX_PATH_LEN];
            sprintf(filePath, "%s/%s", path, ent->d_name);
            // Check if the file is a directory, if yes, scan it recursively
            if (ent->d_type == DT_DIR) {
                scanDirectory(filePath, virusNames, numViruses);
            } else {
                // Check if the file is a virus
                if (isVirus(ent->d_name, virusNames, numViruses)) {
                    printf("%s is a virus!\n", ent->d_name);
                }
            }
        }
        closedir(dir);
    }
}

int main(int argc, char *argv[]) {
    char virusNames[MAX_VIRUS_NAMES][MAX_FILE_NAME_LEN];
    int numViruses = 0;

    // Add virus names to the array
    strcpy(virusNames[numViruses++], "virus1.exe");
    strcpy(virusNames[numViruses++], "virus2.dll");
    strcpy(virusNames[numViruses++], "virus3.sys");

    // Scan the current directory
    scanDirectory(".", virusNames, numViruses);

    return 0;
}