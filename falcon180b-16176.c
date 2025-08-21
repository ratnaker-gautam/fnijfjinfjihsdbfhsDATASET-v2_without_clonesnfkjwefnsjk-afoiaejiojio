//Falcon-180B DATASET v1.0 Category: File handling ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

// Function prototypes
int is_valid_word(char *word);
void read_file(FILE *fp, char *filename);
void write_file(FILE *fp, char *filename);
void count_words(char *line);

int main() {
    char filename[MAX_LINE_LENGTH];
    printf("Enter filename: ");
    fgets(filename, MAX_LINE_LENGTH, stdin);
    filename[strcspn(filename, "\n")] = '\0'; // Remove newline character from filename

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        count_words(line);
    }

    fclose(fp);
    return 0;
}

int is_valid_word(char *word) {
    int length = strlen(word);
    if (length == 0 || length > MAX_WORD_LENGTH) {
        return 0;
    }
    for (int i = 0; i < length; i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

void read_file(FILE *fp, char *filename) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        printf("%s", line);
    }
}

void write_file(FILE *fp, char *filename) {
    printf("Enter text to write to file:\n");
    char line[MAX_LINE_LENGTH];
    fgets(line, MAX_LINE_LENGTH, stdin);
    fprintf(fp, "%s", line);
}

void count_words(char *line) {
    char *word = strtok(line, " ");
    while (word!= NULL) {
        if (is_valid_word(word)) {
            printf("%s\n", word);
        }
        word = strtok(NULL, " ");
    }
}