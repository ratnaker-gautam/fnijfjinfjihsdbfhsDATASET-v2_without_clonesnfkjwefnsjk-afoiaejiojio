//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_FILE_NAME_LENGTH 1024
#define MAX_LINE_LENGTH 1024

typedef struct {
    char filename[MAX_FILE_NAME_LENGTH];
    char contents[MAX_LINE_LENGTH];
} File;

int main() {
    int numFiles;
    printf("Enter the number of files to synchronize: ");
    scanf("%d", &numFiles);

    File files[numFiles];
    for (int i = 0; i < numFiles; i++) {
        printf("Enter the filename for file %d: ", i+1);
        scanf("%s", files[i].filename);

        FILE *fp = fopen(files[i].filename, "r");
        if (fp == NULL) {
            printf("Error: File %s not found.\n", files[i].filename);
            exit(1);
        }

        char line[MAX_LINE_LENGTH];
        while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
            strcat(files[i].contents, line);
        }

        fclose(fp);
    }

    int numMatches = 0;
    char *masterContents;
    printf("Enter the contents of the master file: ");
    scanf("%s", masterContents);

    for (int i = 0; i < numFiles; i++) {
        if (strcmp(files[i].contents, masterContents) == 0) {
            numMatches++;
        }
    }

    if (numMatches == numFiles) {
        printf("All files are synchronized.\n");
    } else {
        printf("Some files are not synchronized.\n");
        for (int i = 0; i < numFiles; i++) {
            if (strcmp(files[i].contents, masterContents)!= 0) {
                printf("File %s is not synchronized.\n", files[i].filename);
            }
        }
    }

    return 0;
}