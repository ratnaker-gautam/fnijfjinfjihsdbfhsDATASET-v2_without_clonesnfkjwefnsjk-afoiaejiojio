//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int word_length;
    WordFrequency words[MAX_WORDS];
    int num_words = 0;
    int i, j;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, 1000, file)!= NULL) {
        i = 0;
        while ((word_length = strcspn(line, " \t\n\r\f\v,.!?;:\"'"))!= 0) {
            if (word_length > MAX_WORD_LENGTH) {
                printf("Error: word is too long\n");
                return 1;
            }
            strncpy(word, &line[i], word_length);
            word[word_length] = '\0';
            i += word_length + 1;

            for (j = 0; j < num_words; j++) {
                if (strcmp(word, words[j].word) == 0) {
                    words[j].count++;
                    break;
                }
            }

            if (j == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: too many words\n");
                    return 1;
                }
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
        }
    }

    fclose(file);

    printf("Total words: %d\n", num_words);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}