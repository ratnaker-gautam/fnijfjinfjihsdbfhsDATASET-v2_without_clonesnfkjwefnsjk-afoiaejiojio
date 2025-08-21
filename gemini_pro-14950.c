//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// File system structure
typedef struct {
    char name[256];
    int size;
    int blocks;
    char data[1024];
} File;

// File system simulation
int main() {
    // Create a file system
    File files[10];
    int numFiles = 0;

    // Create a file
    printf("Creating a file named 'test.txt' with size 1024 bytes...\n");
    strcpy(files[numFiles].name, "test.txt");
    files[numFiles].size = 1024;
    files[numFiles].blocks = 1;
    strcpy(files[numFiles].data, "Hello, world!");
    numFiles++;

    // List the files in the file system
    printf("Listing the files in the file system:\n");
    for (int i = 0; i < numFiles; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }

    // Read a file
    printf("Reading the file 'test.txt'...\n");
    char buffer[1024];
    FILE *fp = fopen("test.txt", "r");
    fread(buffer, 1, 1024, fp);
    fclose(fp);
    printf("Contents of 'test.txt':\n%s\n", buffer);

    // Write to a file
    printf("Writing to the file 'test.txt'...\n");
    fp = fopen("test.txt", "w");
    fwrite("Hello, universe!", 1, 15, fp);
    fclose(fp);

    // Delete a file
    printf("Deleting the file 'test.txt'...\n");
    remove("test.txt");

    // List the files in the file system (again)
    printf("Listing the files in the file system (after deletion):\n");
    for (int i = 0; i < numFiles; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }

    return 0;
}