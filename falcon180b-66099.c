//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define WORD_LENGTH 10

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *file;
    char line[1024];
    char *word;
    Word words[MAX_WORDS];
    int num_words = 0;
    int i;

    file = fopen("spam.txt", "r");
    if (file == NULL) {
        printf("Error: could not open spam.txt\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",\t\n\r");
        while (word!= NULL) {
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
                if (num_words == MAX_WORDS) {
                    printf("Error: too many words in spam.txt\n");
                    exit(1);
                }
            }
            word = strtok(NULL, ",\t\n\r");
        }
    }

    fclose(file);

    for (i = 0; i < num_words; i++) {
        if (words[i].count >= 5) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}