//Falcon-180B DATASET v1.0 Category: File handling ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LEN 1024 // Maximum length of a line
#define MAX_WORD_LEN 32 // Maximum length of a word

typedef struct {
    char *filename; // File name
    FILE *fp; // File pointer
    char line[MAX_LINE_LEN]; // Current line being read
} File;

void init_file(File *file, const char *filename) {
    file->filename = strdup(filename);
    file->fp = fopen(filename, "r");
    if (file->fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }
}

void close_file(File *file) {
    if (file->fp!= NULL) {
        fclose(file->fp);
        free(file->filename);
    }
}

void read_line(File *file) {
    fgets(file->line, MAX_LINE_LEN, file->fp);
    for (int i = 0; i < strlen(file->line); i++) {
        if (file->line[i] == '\n') {
            file->line[i] = '\0';
            break;
        }
    }
}

bool is_word(const char *word) {
    for (int i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return false;
        }
    }
    return true;
}

int count_words(const char *line) {
    int count = 0;
    char *word = strtok(line, " ");
    while (word!= NULL) {
        if (is_word(word)) {
            count++;
        }
        word = strtok(NULL, " ");
    }
    return count;
}

int main() {
    File file;
    init_file(&file, "input.txt");

    int total_words = 0;
    while (true) {
        read_line(&file);
        if (feof(file.fp)) {
            break;
        }

        int words_in_line = count_words(file.line);
        total_words += words_in_line;

        printf("Line %d contains %d words\n", total_words, words_in_line);
    }

    close_file(&file);
    return 0;
}