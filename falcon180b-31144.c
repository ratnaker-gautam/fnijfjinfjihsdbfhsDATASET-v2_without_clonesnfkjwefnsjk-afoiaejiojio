//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000

// Function to count the number of words in a line
int count_words(char *line) {
    int count = 0;
    char *word = strtok(line, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to count the number of lines in a file
int count_lines(FILE *fp) {
    int count = 0;
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        count++;
    }
    return count;
}

// Function to count the number of characters in a line
int count_chars(char *line) {
    int count = 0;
    while (*line!= '\0') {
        count++;
        line++;
    }
    return count;
}

// Function to count the number of words, lines and characters in a file
void word_count(FILE *fp) {
    int line_count = 0, word_count = 0, char_count = 0;
    char line[MAX_LINE_LEN];

    // Read the file line by line
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        line_count++;

        // Count the number of words in each line
        int words_in_line = count_words(line);
        word_count += words_in_line;

        // Count the number of characters in each line
        int chars_in_line = count_chars(line);
        char_count += chars_in_line;
    }

    // Print the word count, line count and character count
    printf("Word count: %d\n", word_count);
    printf("Line count: %d\n", line_count);
    printf("Character count: %d\n", char_count);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    word_count(fp);

    fclose(fp);
    return 0;
}