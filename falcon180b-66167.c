//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: enthusiastic
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE* file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        int i = 0;
        while (isspace(line[i])) {
            i++;
        }
        int j = 0;
        while (line[i]!= '\0' &&!isspace(line[i])) {
            word[j++] = tolower(line[i++]);
        }
        word[j] = '\0';

        for (int k = 0; k < num_words; k++) {
            if (strcmp(word, words[k].word) == 0) {
                words[k].count++;
                break;
            }
        }

        if (num_words == MAX_WORDS) {
            printf("Error: maximum number of words reached.\n");
            return 1;
        }

        strcpy(words[num_words].word, word);
        words[num_words].count = 1;
        num_words++;
    }

    fclose(file);

    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}