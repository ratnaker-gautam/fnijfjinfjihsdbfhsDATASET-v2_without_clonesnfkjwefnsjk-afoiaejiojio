//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 100

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char path[MAX_FILE_NAME_LENGTH];
    int modified;
} File;

void readFiles(File files[], int *numFiles) {
    FILE *fp;
    char line[MAX_FILE_NAME_LENGTH];
    int i = 0;

    fp = fopen("file_list.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file list.\n");
        exit(1);
    }

    while (fgets(line, MAX_FILE_NAME_LENGTH, fp)!= NULL) {
        strcpy(files[i].name, line);
        strcpy(files[i].path, "");
        files[i].modified = 0;
        i++;
    }

    *numFiles = i;

    fclose(fp);
}

void synchronizeFiles(File localFiles[], int numLocalFiles, File remoteFiles[], int numRemoteFiles) {
    int i, j;

    for (i = 0; i < numLocalFiles; i++) {
        for (j = 0; j < numRemoteFiles; j++) {
            if (strcmp(localFiles[i].name, remoteFiles[j].name) == 0) {
                if (localFiles[i].modified || remoteFiles[j].modified) {
                    if (localFiles[i].modified) {
                        printf("Uploading %s\n", localFiles[i].path);
                    } else {
                        printf("Downloading %s\n", remoteFiles[j].path);
                    }
                    localFiles[i].modified = 0;
                    remoteFiles[j].modified = 0;
                }
            }
        }
    }
}

void updateFileList(File files[], int numFiles) {
    FILE *fp;
    int i;

    fp = fopen("file_list.txt", "w");
    if (fp == NULL) {
        printf("Error: Could not open file list.\n");
        exit(1);
    }

    for (i = 0; i < numFiles; i++) {
        fprintf(fp, "%s\n", files[i].name);
    }

    fclose(fp);
}

int main() {
    File localFiles[MAX_FILES];
    File remoteFiles[MAX_FILES];
    int numLocalFiles = 0, numRemoteFiles = 0;

    readFiles(localFiles, &numLocalFiles);
    readFiles(remoteFiles, &numRemoteFiles);

    synchronizeFiles(localFiles, numLocalFiles, remoteFiles, numRemoteFiles);

    updateFileList(localFiles, numLocalFiles);
    updateFileList(remoteFiles, numRemoteFiles);

    return 0;
}