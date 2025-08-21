//MISTRAL-7B DATASET v1.0 Category: Text Summarizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_LENGTH 256

typedef struct Word {
    char *word;
    int frequency;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void add_word(char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcasecmp(words[i].word, word) == 0) {
            words[i].frequency++;
            return;
        }
    }

    if (num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }

    words[num_words].word = strdup(word);
    words[num_words].frequency = 1;
    num_words++;
}

void process_line(char *line) {
    char *token;
    char word[MAX_LENGTH];
    int length;

    token = strtok(line, " .,\n:;!");
    while (token != NULL) {
        length = strlen(token);
        for (int i = 0; i < length; i++) {
            word[i] = tolower(token[i]);
        }
        word[length] = '\0';
        add_word(word);
        token = strtok(NULL, " .,\n:;!");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    char line[MAX_LENGTH];
    while (fgets(line, sizeof(line), file) != NULL) {
        process_line(line);
    }

    fclose(file);

    printf("Summary:\n");

    for (int i = 0; i < num_words; i++) {
        if (words[i].frequency > 5) {
            printf("%s (%d)\n", words[i].word, words[i].frequency);
        }
    }

    for (int i = 0; i < num_words; i++) {
        free(words[i].word);
    }

    return 0;
}