//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char fileName[MAX_FILE_NAME_LENGTH];
    FILE *file;
} File;

int main() {
    char line[MAX_LINE_LENGTH];
    char fileName[MAX_FILE_NAME_LENGTH];
    File file;

    // prompt user for file name
    printf("Enter file name: ");
    fgets(fileName, MAX_FILE_NAME_LENGTH, stdin);
    strtok(fileName, "\n");

    // open file for reading
    file.file = fopen(fileName, "r");
    if (file.file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // create backup file name
    strcpy(fileName, "backup_");
    strcat(fileName, fileName);

    // open backup file for writing
    file.file = fopen(fileName, "w");
    if (file.file == NULL) {
        printf("Error creating backup file.\n");
        exit(1);
    }

    // read file line by line and write to backup file
    while (fgets(line, MAX_LINE_LENGTH, file.file)!= NULL) {
        fprintf(file.file, "%s", line);
    }

    // close files
    fclose(file.file);
    fclose(file.file);

    printf("Backup completed successfully.\n");
    return 0;
}