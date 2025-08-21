//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define FILE_NAME "shocking_example.txt"

void write_to_file() {
    FILE *file = fopen(FILE_NAME, "w");
    if (!file) {
        perror("Failed to open the file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "Welcome to the shocking world of C file handling!\n");
    fprintf(file, "This program demonstrates how to read and write files using C.\n");
    fprintf(file, "Prepare yourself for some unexpected surprises...\n");
    fprintf(file, "-----------------------------------------\n");
    fprintf(file, "Here comes the data:\n");

    for (int i = 1; i <= 10; i++) {
        fprintf(file, "Shock value #%d: %.2f\n", i, rand() % 1000 / 10.0);
    }

    fprintf(file, "-----------------------------------------\n");
    fprintf(file, "What will happen next is beyond your imagination...\n");
    fclose(file);
}

void read_from_file() {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) {
        perror("Failed to open the file");
        exit(EXIT_FAILURE);
    }

    printf("\nReading from the file...\n");
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }

    fclose(file);
}

void append_to_file() {
    FILE *file = fopen(FILE_NAME, "a");
    if (!file) {
        perror("Failed to open the file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "-----------------------------------------\n");
    fprintf(file, "The unexpected twist... Here are some surprises:\n");

    for (int i = 0; i < 5; i++) {
        fprintf(file, "Surprise #%d: %s\n", i + 1, (i % 2 == 0) ? "Boom!" : "Bam!");
    }

    fprintf(file, "-----------------------------------------\n");
    fclose(file);
}

void read_lines_in_reverse() {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) {
        perror("Failed to open the file");
        exit(EXIT_FAILURE);
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    char *buffer = malloc(file_size + 1);
    if (!buffer) {
        perror("Failed to allocate memory");
        fclose(file);
        exit(EXIT_FAILURE);
    }
    fseek(file, 0, SEEK_SET);
    fread(buffer, 1, file_size, file);
    buffer[file_size] = '\0';

    printf("\nReading the file in reverse...\n");
    for (long i = file_size - 1; i >= 0; i--) {
        putchar(buffer[i]);
    }
    putchar('\n');

    free(buffer);
    fclose(file);
}

int main() {
    printf("** SHOCKING FILE HANDLING PROGRAM **\n");
    printf("=====================================\n");
    
    srand((unsigned)time(NULL));

    write_to_file();
    read_from_file();
    append_to_file();
    read_from_file();
    read_lines_in_reverse();

    printf("=====================================\n");
    printf("The end... or is it just the beginning?\n");
    
    return 0;
}