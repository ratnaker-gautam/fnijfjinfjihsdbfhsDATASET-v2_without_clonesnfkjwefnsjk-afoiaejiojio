//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
    char *english;
    char *cat;
} Word;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    Word words[MAX_WORDS];
    int num_words = 0;

    char line[1024];
    while (fgets(line, sizeof(line), input_file)!= NULL) {
        char *token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Too many words in input file.\n");
                fclose(input_file);
                return 1;
            }

            Word *word = &words[num_words];
            word->english = strdup(token);
            word->cat = NULL;

            num_words++;

            token = strtok(NULL, " \t\r\n");
        }
    }

    fclose(input_file);

    for (int i = 0; i < num_words; i++) {
        Word *word = &words[i];
        char *cat_word = strdup(word->english);
        for (int j = 0; j < strlen(cat_word); j++) {
            cat_word[j] = toupper(cat_word[j]);
        }
        word->cat = cat_word;
    }

    printf("Enter a sentence to translate:\n");
    char sentence[1024];
    fgets(sentence, sizeof(sentence), stdin);

    char *token = strtok(sentence, " \t\r\n");
    while (token!= NULL) {
        int word_index = -1;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(words[i].english, token) == 0) {
                word_index = i;
                break;
            }
        }

        if (word_index >= 0) {
            printf("%s ", words[word_index].cat);
        } else {
            printf("%s ", token);
        }

        token = strtok(NULL, " \t\r\n");
    }

    printf("\n");

    return 0;
}