//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PATH 1024
#define MAX_LINE_LENGTH 1024

int main(void) {
    // Define file names and paths
    char filename[MAX_PATH];
    char filepath[MAX_PATH];
    char line[MAX_LINE_LENGTH];

    // Get the current working directory
    getcwd(filepath, MAX_PATH);

    // Ask the user for a file name
    printf("Enter a file name: ");
    fgets(filename, MAX_PATH, stdin);

    // Check if the file exists
    if (access(filename, F_OK) != 0) {
        printf("File does not exist. Please enter a different name.\n");
        getchar();
        main();
    }

    // Open the file in read-write mode
    FILE *file = fopen(filename, "r+");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    // Read the contents of the file
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        // Check if the line contains the word "automated"
        if (strstr(line, "automated") != NULL) {
            // If it does, print the line and move on to the next one
            printf("%s\n", line);
        } else {
            // If it doesn't, append the line to the end of the file
            fprintf(file, "%s\n", line);
        }
    }

    // Close the file
    fclose(file);

    // Remove any blank lines from the end of the file
    FILE *file2 = fopen(filename, "r");
    if (!file2) {
        perror("Error opening file");
        return 1;
    }
    char buffer[MAX_LINE_LENGTH];
    while (fgets(buffer, MAX_LINE_LENGTH, file2) != NULL) {
        if (strlen(buffer) > 0) {
            fprintf(file, "%s\n", buffer);
        }
    }
    fclose(file2);

    return 0;
}