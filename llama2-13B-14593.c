//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to read a file and print its contents
void readFile(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: File not found\n");
        return;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file)) {
        printf("%s\n", buffer);
    }

    fclose(file);
}

// Function to write a file and print its contents
void writeFile(char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: File not found\n");
        return;
    }

    char buffer[1024];
    gets(buffer);
    fputs(buffer, file);

    fclose(file);
}

int main() {
    char filename[] = "myfile.txt";

    // Read the file
    readFile(filename);

    // Write some data to the file
    char data[] = "Hello, world!";
    writeFile(filename);

    // Append some more data to the file
    char *appendData = "This is an appendage!";
    fileAppend(filename, appendData);

    // Print the file contents again
    readFile(filename);

    return 0;
}

// Function to append data to a file
void fileAppend(char *filename, char *data) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        printf("Error: File not found\n");
        return;
    }

    fputs(data, file);

    fclose(file);
}