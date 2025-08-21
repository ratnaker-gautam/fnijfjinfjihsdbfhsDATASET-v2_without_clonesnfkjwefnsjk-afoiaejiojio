//Falcon-180B DATASET v1.0 Category: File handling ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FILE_NAME_LENGTH 256

// Function to read a text file and count the number of words
int countWordsInFile(FILE* file, int* wordCount) {
    char line[MAX_LINE_LENGTH];
    char* word;
    int count = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count++;

        word = strtok(line, " \t\r\n\f\v");
        while (word!= NULL) {
            count++;
            word = strtok(NULL, " \t\r\n\f\v");
        }
    }

    *wordCount = count;
    return 0;
}

// Function to write the word count to a file
int writeWordCountToFile(FILE* file, int wordCount) {
    fprintf(file, "Number of words: %d\n", wordCount);
    return 0;
}

// Function to prompt the user for a file name
char* promptForFileName(char* fileName, int fileNameLength) {
    printf("Enter file name: ");
    fgets(fileName, fileNameLength, stdin);
    fileName[strcspn(fileName, "\n")] = '\0';

    return fileName;
}

// Function to prompt the user for a file name and read the file
int readFile(char* fileName, int fileNameLength, FILE** file, int* wordCount) {
    FILE* fp;

    if ((fp = fopen(fileName, "r")) == NULL) {
        printf("Error opening file.\n");
        return -1;
    }

    *file = fp;
    countWordsInFile(fp, wordCount);

    return 0;
}

// Function to prompt the user for a file name and write to the file
int writeToFile(char* fileName, int fileNameLength, FILE** file, int wordCount) {
    FILE* fp;

    if ((fp = fopen(fileName, "w")) == NULL) {
        printf("Error opening file.\n");
        return -1;
    }

    *file = fp;
    writeWordCountToFile(fp, wordCount);

    fclose(fp);
    return 0;
}

// Main function
int main() {
    char fileName[MAX_FILE_NAME_LENGTH];
    char* fileNamePtr = promptForFileName(fileName, MAX_FILE_NAME_LENGTH);
    FILE* file;
    int wordCount;

    if (fileNamePtr == NULL) {
        printf("Error reading file name.\n");
        return -1;
    }

    if (readFile(fileName, MAX_FILE_NAME_LENGTH, &file, &wordCount)!= 0) {
        return -1;
    }

    if (writeToFile(fileName, MAX_FILE_NAME_LENGTH, &file, wordCount)!= 0) {
        return -1;
    }

    printf("Program completed successfully.\n");
    return 0;
}