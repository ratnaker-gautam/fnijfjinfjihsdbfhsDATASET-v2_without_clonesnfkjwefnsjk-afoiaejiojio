//MISTRAL-7B DATASET v1.0 Category: File system simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

int main() {
    int ret;
    mode_t perm = 0755;

    // Create directory
    ret = mkdir("MyDirectory", perm);
    if (ret < 0) {
        perror("Error creating directory");
        return 1;
    }

    printf("Directory 'MyDirectory' created successfully.\n");

    // Change to the new directory
    ret = chdir("MyDirectory");
    if (ret < 0) {
        perror("Error changing directory");
        return 1;
    }

    // Create file
    char filename[] = "MyFile.txt";
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error creating file");
        return 1;
    }

    printf("File 'MyFile.txt' created successfully.\n");

    // Write to file
    fprintf(file, "Hello World!\n");

    // Close file
    fclose(file);

    printf("Text 'Hello World!' written to file 'MyFile.txt'\n");

    // Change back to root directory
    ret = chdir("..");
    if (ret < 0) {
        perror("Error changing directory");
        return 1;
    }

    printf("Successfully wrote to file and changed back to root directory.\n");

    return 0;
}