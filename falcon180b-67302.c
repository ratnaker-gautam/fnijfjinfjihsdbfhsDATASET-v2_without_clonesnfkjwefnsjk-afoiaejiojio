//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define NUM_OF_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *file;
    Word words[NUM_OF_WORDS];
    int num_of_words = 0;
    char line[100];

    file = fopen("dictionary.txt", "r");
    if (file == NULL) {
        printf("Dictionary file not found!\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (strlen(word) <= MAX_WORD_LENGTH) {
                int i;
                for (i = 0; i < num_of_words; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == num_of_words) {
                    strcpy(words[num_of_words].word, word);
                    words[num_of_words].count = 1;
                    num_of_words++;
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Enter the text to spell check:\n");
    char text[1000];
    fgets(text, sizeof(text), stdin);

    char *token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_of_words; i++) {
            if (strcmp(words[i].word, token) == 0) {
                printf("%s (correct)\n", token);
            } else {
                printf("%s (incorrect)\n", token);
            }
        }
        token = strtok(NULL, ",.?!;:");
    }

    return 0;
}