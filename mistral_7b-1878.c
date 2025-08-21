//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_WORDS 100
#define MAX_POEM_LINES 20

typedef struct {
    char word[MAX_WORDS];
    int count;
} Word;

void process_line(char *line, Word words[MAX_WORDS]) {
    char *token;
    int i = 0;

    token = strtok(line, " ,.;:\"'()[]{}\t\n");
    while (token != NULL && i < MAX_WORDS) {
        strcpy(words[i].word, token);
        words[i++].count = 1;
        token = strtok(NULL, " ,.;:\"'()[]{}\t\n");
    }
}

void print_poem(Word words[MAX_WORDS]) {
    int i, j, k;
    int lines_filled[MAX_POEM_LINES] = { 0 };
    char poem[MAX_POEM_LINES][MAX_LINE];

    for (i = 0; i < MAX_WORDS; i++) {
        for (j = 0; j < MAX_POEM_LINES; j++) {
            if (lines_filled[j] < MAX_WORDS / 2 && words[i].count > 0) {
                strcat(poem[j], words[i].word);
                strcat(poem[j], " ");
                words[i].count--;
                lines_filled[j]++;
                break;
            }
        }
        if (j == MAX_POEM_LINES) {
            printf("Poem is full, skipping word: %s\n", words[i].word);
        }
    }

    for (i = 0; i < MAX_POEM_LINES && i < 20; i++) {
        printf("%s\n", poem[i]);
    }
}

int main() {
    FILE *log_file;
    char line[MAX_LINE];
    Word words[MAX_WORDS];

    if ((log_file = fopen("log.txt", "r")) == NULL) {
        perror("Error opening log file");
        return 1;
    }

    while (fgets(line, MAX_LINE, log_file) != NULL) {
        process_line(line, words);
    }

    fclose(log_file);
    print_poem(words);

    return 0;
}