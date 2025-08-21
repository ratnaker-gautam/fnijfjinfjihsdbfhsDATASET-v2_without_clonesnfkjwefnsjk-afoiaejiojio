//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_NAME_LEN 256
#define MAX_LINE_LEN 1024

// Function to read a file line by line and print it
void print_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, file) != NULL) {
        printf("%s\n", line);
    }

    fclose(file);
}

// Function to write a file line by line
void write_file(const char *filename, const char *lines) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LEN];
    strcpy(line, lines);
    fputs(line, file);

    fclose(file);
}

int main() {
    // Peaceful forest example
    char *file_names[] = {"peaceful_forest.txt", "trees.txt", "animals.txt"};
    char *lines[] = {
        "The forest is a peaceful place.",
        "The trees sway gently in the breeze.",
        "The animals roam freely.",
    };

    for (int i = 0; i < sizeof(file_names) / sizeof(char *); i++) {
        print_file(file_names[i]);
    }

    for (int i = 0; i < sizeof(lines) / sizeof(char *); i++) {
        write_file(file_names[i], lines[i]);
    }

    return 0;
}