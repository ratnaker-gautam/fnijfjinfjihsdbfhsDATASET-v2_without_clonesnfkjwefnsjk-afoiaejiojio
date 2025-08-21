//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *token;
    struct Word words[MAX_WORD_COUNT];
    int num_words = 0;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int word_length = strlen(token);
            if (word_length > MAX_WORD_LENGTH) {
                printf("Error: word '%s' is too long.\n", token);
                return 1;
            }
            if (num_words >= MAX_WORD_COUNT) {
                printf("Error: too many words.\n");
                return 1;
            }
            strcpy(words[num_words].word, token);
            words[num_words].count = 1;
            num_words++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}