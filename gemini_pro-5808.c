//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_FILES 100

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    time_t timestamp;
    int size;
} FileEntry;

FileEntry files[MAX_FILES];
int numFiles = 0;

void addFile(char *name, time_t timestamp, int size) {
    if (numFiles >= MAX_FILES) {
        fprintf(stderr, "Error: Too many files\n");
        return;
    }
    strcpy(files[numFiles].name, name);
    files[numFiles].timestamp = timestamp;
    files[numFiles].size = size;
    numFiles++;
}

void printFiles() {
    for (int i = 0; i < numFiles; i++) {
        printf("%s %ld %d\n", files[i].name, files[i].timestamp, files[i].size);
    }
}

int main() {
    // Get the current time
    time_t now = time(NULL);

    // Add some files to the list
    addFile("file1.txt", now, 100);
    addFile("file2.txt", now, 200);
    addFile("file3.txt", now, 300);

    // Print the list of files
    printFiles();

    return 0;
}