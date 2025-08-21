//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_FILE_NAME 256
#define MAX_LINE_LENGTH 1024

// Function to read a file line by line and print it to the console
void readFile(const char *filePath) {
    FILE *file = fopen(filePath, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        printf("%s\n", line);
    }

    fclose(file);
}

// Function to write a file line by line and print it to the console
void writeFile(const char *filePath) {
    FILE *file = fopen(filePath, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    printf("Enter a line to write to the file: ");
    fgets(line, MAX_LINE_LENGTH, stdin);
    fputs(line, file);

    while (1) {
        printf("Add another line? (y/n): ");
        char choice = getchar();
        if (choice == 'n') break;
        fputs("\n", file);
    }

    fclose(file);
}

int main() {
    // Example usage of readFile and writeFile functions
    readFile("example.txt");
    writeFile("new_example.txt");

    // Create a new file with a random name and contents
    char filename[MAX_FILE_NAME];
    generateRandomFilename(filename);
    writeFile(filename);

    // Delete the newly created file after 5 seconds
    sleep(5);
    unlink(filename);

    return 0;
}

// Generate a random filename with a mix of letters and numbers
void generateRandomFilename(char *filename) {
    int i;
    for (i = 0; i < MAX_FILE_NAME; i++) {
        filename[i] = 'a' + (rand() % 26) + (rand() % 10);
    }
}