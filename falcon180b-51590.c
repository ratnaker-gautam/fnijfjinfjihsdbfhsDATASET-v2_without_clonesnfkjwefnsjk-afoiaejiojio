//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_WORD_COUNT 1000

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct line {
    char text[MAX_LINE_LENGTH];
    int word_count;
    struct word words[MAX_WORD_COUNT];
};

void init_word(struct word *word) {
    strcpy(word->word, "");
    word->count = 0;
}

void init_line(struct line *line) {
    strcpy(line->text, "");
    line->word_count = 0;
    for (int i = 0; i < MAX_WORD_COUNT; i++) {
        init_word(&line->words[i]);
    }
}

void add_word(struct line *line, char *word) {
    for (int i = 0; i < line->word_count; i++) {
        if (strcmp(line->words[i].word, word) == 0) {
            line->words[i].count++;
            return;
        }
    }
    if (line->word_count >= MAX_WORD_COUNT) {
        printf("Error: Maximum word count reached.\n");
        exit(1);
    }
    strcpy(line->words[line->word_count].word, word);
    line->words[line->word_count].count = 1;
    line->word_count++;
}

void print_line(struct line *line) {
    printf("Line %d:\n", line->word_count);
    for (int i = 0; i < line->word_count; i++) {
        printf("%s: %d\n", line->words[i].word, line->words[i].count);
    }
}

void read_file(FILE *file, struct line *line) {
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        add_word(line, word);
    }
}

int main() {
    FILE *file;
    struct line line;
    init_line(&line);
    printf("Enter file name: ");
    scanf("%s", line.text);
    file = fopen(line.text, "r");
    if (file == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }
    read_file(file, &line);
    fclose(file);
    print_line(&line);
    return 0;
}