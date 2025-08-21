//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: active
#include <stdio.h>
#include <string.h>

// File structure
struct File {
    char name[50];
    int size;
    char data[1000];
};

// File system structure
struct FileSystem {
    int numFiles;
    struct File files[100];
};

// Function to recover a file from a file system
int recoverFile(struct FileSystem *fs, char *fileName) {
    // Find the file in the file system
    for (int i = 0; i < fs->numFiles; i++) {
        if (strcmp(fs->files[i].name, fileName) == 0) {
            // File found, recover it
            printf("File '%s' recovered:\n", fileName);
            printf("%s\n", fs->files[i].data);
            return 1;
        }
    }

    // File not found
    printf("File '%s' not found.\n", fileName);
    return 0;
}

int main() {
    // Create a file system
    struct FileSystem fs;
    fs.numFiles = 0;

    // Add some files to the file system
    strcpy(fs.files[0].name, "file1.txt");
    fs.files[0].size = 100;
    strcpy(fs.files[0].data, "This is the first file.");

    strcpy(fs.files[1].name, "file2.txt");
    fs.files[1].size = 200;
    strcpy(fs.files[1].data, "This is the second file.");

    // Recover a file from the file system
    recoverFile(&fs, "file2.txt");

    return 0;
}