//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

// Function to read a line of text from a file and store it in a string
char* read_line(FILE* file) {
    char line[MAX_WORD_LENGTH];
    char* word = fgets(line, MAX_WORD_LENGTH, file);
    if (word == NULL) {
        return NULL;
    }
    return strdup(word);
}

// Function to count the number of words in a line of text
int count_words(char* line) {
    int count = 0;
    char* word = strtok(line, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to print a line of text with words separated by a space
void print_line(char* line) {
    printf("%s", line);
}

int main() {
    FILE* file;
    char* line;
    int num_lines = 0;
    int num_words = 0;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while ((line = read_line(file))!= NULL) {
        num_lines++;
        num_words += count_words(line);
        print_line(line);
        free(line);
    }

    printf("\nTotal lines: %d\n", num_lines);
    printf("Total words: %d\n", num_words);

    fclose(file);

    return 0;
}