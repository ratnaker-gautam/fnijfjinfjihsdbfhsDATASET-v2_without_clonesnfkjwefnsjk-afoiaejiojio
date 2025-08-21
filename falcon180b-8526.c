//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VIRUS_SIGNATURE "ThisIsAVirus"
#define FILE_BUFFER_SIZE 1024

int isInfected(char *filePath) {
    FILE *file;
    char buffer[FILE_BUFFER_SIZE];
    int found = 0;

    file = fopen(filePath, "rb");
    if (file == NULL) {
        printf("Error: Cannot open file %s.\n", filePath);
        return -1;
    }

    while (fread(buffer, 1, FILE_BUFFER_SIZE, file) > 0) {
        if (strstr(buffer, VIRUS_SIGNATURE)!= NULL) {
            found = 1;
            break;
        }
    }

    fclose(file);

    if (found) {
        printf("Virus found in file %s.\n", filePath);
    } else {
        printf("File %s is clean.\n", filePath);
    }

    return found;
}

int main(int argc, char **argv) {
    int numFiles = 0;
    int numInfected = 0;

    if (argc < 2) {
        printf("Usage: %s <file1> [file2]...\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        char *filePath = argv[i];
        int isInfectedResult = isInfected(filePath);

        if (isInfectedResult == -1) {
            numFiles++;
        } else if (isInfectedResult) {
            numInfected++;
        }
    }

    if (numInfected > 0) {
        printf("Found %d infected file(s).\n", numInfected);
        return 1;
    } else {
        printf("All %d file(s) are clean.\n", numFiles);
        return 0;
    }
}