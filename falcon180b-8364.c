//Falcon-180B DATASET v1.0 Category: System administration ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_LINE_SIZE 1024

int main(int argc, char *argv[]) {
    char *filename = "example.txt";
    char line[MAX_LINE_SIZE];
    int count = 0;
    int letter_count = 0;
    int word_count = 0;
    int sentence_count = 0;

    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        count++;

        letter_count += strlen(line);

        // Remove newline character from the end of the line
        line[strcspn(line, "\n")] = '\0';

        // Count words in the line
        char *token = strtok(line, " ");
        while (token!= NULL) {
            word_count++;
            token = strtok(NULL, " ");
        }

        // Count sentences in the line
        char *punctuations = ".?!";
        char *sentence_start = strtok(line, punctuations);
        while (sentence_start!= NULL) {
            sentence_count++;
            sentence_start = strtok(NULL, punctuations);
        }
    }

    printf("Total lines: %d\n", count);
    printf("Total letters: %d\n", letter_count);
    printf("Total words: %d\n", word_count);
    printf("Total sentences: %d\n", sentence_count);

    fclose(file);

    return 0;
}