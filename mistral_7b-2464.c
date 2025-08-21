//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 50
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} Word;

int main(int argc, char **argv) {
    FILE *file;
    Word words[MAX_WORDS];
    int num_words = 0;
    char line[1024];
    char *token;

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        token = strtok(line, " ,.!?:;()[]{}<>\t\n");
        while (token != NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcasecmp(words[i].word, token) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Too many words, increase MAX_WORDS\n");
                    fclose(file);
                    return 1;
                }
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " ,.!?:;()[]{}<>\t\n");
        }
    }

    fclose(file);

    printf("\nWord Frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s : %d\n", words[i].word, words[i].count);
    }

    return 0;
}