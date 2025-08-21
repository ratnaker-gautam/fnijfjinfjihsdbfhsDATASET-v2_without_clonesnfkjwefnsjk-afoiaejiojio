//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

typedef struct Word {
    char word[50];
    int count;
} Word;

int main() {
    FILE *file;
    char line[1000];
    char *token;
    char *delimiters = ",.?!;:()\"'-";
    int num_words = 0;
    Word words[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        num_words = 0;
        token = strtok(line, delimiters);
        while (token!= NULL) {
            if (strlen(token) > 0) {
                for (int i = 0; i < num_words; i++) {
                    if (strcmp(words[i].word, token) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (num_words < MAX_WORDS) {
                    strcpy(words[num_words].word, token);
                    words[num_words].count = 1;
                    num_words++;
                }
            }
            token = strtok(NULL, delimiters);
        }
    }

    fclose(file);

    printf("Word Count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}