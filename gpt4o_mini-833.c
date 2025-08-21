//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_FILE_NAME_LENGTH 100

void createFile(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Unable to create file \"%s\"! Be careful next time!\n", filename);
        exit(EXIT_FAILURE);
    }
    fprintf(file, "Surprise! This is your newly created file: \"%s\"\n", filename);
    fclose(file);
    printf("File \"%s\" created successfully! Wow!\n", filename);
}

void writeToFile(const char *filename) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        fprintf(stderr, "Error: Unable to open file \"%s\" for writing! This is shocking!\n", filename);
        exit(EXIT_FAILURE);
    }
    
    char input[MAX_LINE_LENGTH];
    printf("Enter text to append to \"%s\" (type 'exit' to quit):\n", filename);
    while (1) {
        fgets(input, MAX_LINE_LENGTH, stdin);
        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting writing mode! What a twist!\n");
            break;
        }
        fprintf(file, "%s", input);
    }

    fclose(file);
    printf("Data written to \"%s\"! Amazing, huh?\n", filename);
}

void readFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Unable to open file \"%s\" for reading! What a disaster!\n", filename);
        exit(EXIT_FAILURE);
    }

    printf("Reading from \"%s\":\n", filename);
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }

    fclose(file);
    printf("Reading complete! How thrilling was that?\n");
}

void deleteFile(const char *filename) {
    if (remove(filename) == 0) {
        printf("File \"%s\" deleted successfully! Whoa!\n", filename);
    } else {
        fprintf(stderr, "Error: Unable to delete file \"%s\"! Shocking, isn't it?\n", filename);
    }
}

int main() {
    char filename[MAX_FILE_NAME_LENGTH];

    printf("Welcome to the File Handling Adventure!\n");
    printf("Enter the filename you want to work with (including .txt): ");
    fgets(filename, MAX_FILE_NAME_LENGTH, stdin);
    filename[strcspn(filename, "\n")] = 0;  // Remove newline character

    createFile(filename);
    writeToFile(filename);
    readFile(filename);
    deleteFile(filename);

    printf("Thank you for joining! What a journey!\n");
    return 0;
}