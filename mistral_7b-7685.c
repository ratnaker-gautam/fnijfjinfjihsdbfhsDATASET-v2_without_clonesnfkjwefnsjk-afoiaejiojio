//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_WORDS 1000
#define WORD_LENGTH 50
typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;
Word words[MAX_WORDS];
int num_words = 0;
void process_line(char *line) {
    char word[WORD_LENGTH];
    int i;
    char *token;
    for (i = 0; i < strlen(line); i++) {
        if (isalnum(line[i])) {
            word[i] = tolower(line[i]);
        } else {
            if (i > 0 && isalnum(word[i - 1])) {
                word[i] = '\0';
                token = strtok(&line[i], " ");
                int found = 0;
                for (int j = 0; j < num_words; j++) {
                    if (strcmp(words[j].word, token) == 0) {
                        words[j].count++;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    strcpy(words[num_words].word, token);
                    words[num_words].count = 1;
                    num_words++;
                }
                if (num_words == MAX_WORDS) {
                    printf("Error: too many words\n");
                    exit(1);
                }
            }
        }
    }
}
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(1);
    }
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        process_line(line);
    }
    fclose(file);
    printf("Post-apocalyptic Word Frequency Counter:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
    return 0;
}