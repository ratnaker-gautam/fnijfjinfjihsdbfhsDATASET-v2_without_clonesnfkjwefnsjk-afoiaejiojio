//Falcon-180B DATASET v1.0 Category: File handling ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 32
#define MAX_FILE_COUNT 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    FILE *file;
} File;

int main() {
    int file_count = 0;
    File files[MAX_FILE_COUNT];

    printf("Welcome to the File Handling Program!\n");

    // Open a file for reading and writing
    File *file1 = &files[file_count++];
    strcpy(file1->name, "file1.txt");
    file1->file = fopen(file1->name, "w+");
    if (file1->file == NULL) {
        printf("Error: Could not open %s for writing.\n", file1->name);
        return 1;
    }

    // Write some data to the file
    char data[] = "Hello, world!\n";
    fprintf(file1->file, "%s", data);

    // Append more data to the file
    char data2[] = "This is a test.\n";
    fprintf(file1->file, "%s", data2);

    // Close the file
    fclose(file1->file);

    // Open the same file for reading
    file1->file = fopen(file1->name, "r");
    if (file1->file == NULL) {
        printf("Error: Could not open %s for reading.\n", file1->name);
        return 1;
    }

    // Read the data from the file
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file1->file)!= NULL) {
        printf("%s", line);
    }

    // Close the file
    fclose(file1->file);

    // Open another file for reading
    File *file2 = &files[file_count++];
    strcpy(file2->name, "file2.txt");
    file2->file = fopen(file2->name, "r");
    if (file2->file == NULL) {
        printf("Error: Could not open %s for reading.\n", file2->name);
        return 1;
    }

    // Read the data from the file
    while (fgets(line, MAX_LINE_LENGTH, file2->file)!= NULL) {
        printf("%s", line);
    }

    // Close the file
    fclose(file2->file);

    return 0;
}