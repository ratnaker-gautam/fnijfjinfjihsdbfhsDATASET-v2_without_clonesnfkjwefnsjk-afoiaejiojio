//Falcon2-11B DATASET v1.0 Category: Data recovery tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check for the existence of a file
int isFileExists(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file!= NULL) {
        fclose(file);
        return 1;
    }
    return 0;
}

// Function to read a file line by line
int readFileLineByLine(const char *filename, int *numLines) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        return -1;
    }

    int lineCount = 0;
    char line[1000];
    while (fgets(line, sizeof(line), file)) {
        lineCount++;
    }
    fclose(file);

    if (numLines!= NULL) {
        *numLines = lineCount;
    }
    return lineCount;
}

// Function to recover data from a corrupted file
int recoverData(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        return -1;
    }

    int lineCount = readFileLineByLine(filename, NULL);
    fclose(file);

    if (lineCount <= 0) {
        printf("Error: File is empty\n");
        return -1;
    }

    int numLines = lineCount;

    // Allocate memory for data
    char *data = (char *)malloc(sizeof(char) * (numLines * 100));
    if (data == NULL) {
        printf("Error: Memory allocation failed\n");
        return -1;
    }

    FILE *outfile = fopen("recovered.dat", "w");
    if (outfile == NULL) {
        printf("Error: Unable to open output file\n");
        return -1;
    }

    // Read data from file and write to output file
    char *ptr = data;
    for (int i = 0; i < numLines; i++) {
        int len = fread(ptr, sizeof(char), 100, file);
        ptr += len;
        fwrite(ptr, sizeof(char), 100, outfile);
    }

    fclose(file);
    fclose(outfile);

    printf("Data recovered successfully\n");
    return 0;
}

int main() {
    const char *filename = "corrupted.dat";
    if (isFileExists(filename)) {
        recoverData(filename);
    } else {
        printf("Error: File %s does not exist\n", filename);
    }

    return 0;
}