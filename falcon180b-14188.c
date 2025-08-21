//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    char translation[MAX_WORD_LEN];
} Word;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_WORD_LEN];
    Word words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, MAX_WORD_LEN, input_file)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Too many words. Increase MAX_WORDS.\n");
                return 1;
            }

            strcpy(words[num_words].word, word);
            words[num_words].translation[0] = '\0';
            num_words++;

            word = strtok(NULL, " ");
        }
    }

    fclose(input_file);

    int i;
    for (i = 0; i < num_words; i++) {
        printf("Enter translation for %s: ", words[i].word);
        fgets(words[i].translation, MAX_WORD_LEN, stdin);
        words[i].translation[strcspn(words[i].translation, "\n")] = '\0';
    }

    output_translations(words, num_words);

    return 0;
}

void output_translations(Word words[], int num_words) {
    printf("Translations:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s -> %s\n", words[i].word, words[i].translation);
    }
}