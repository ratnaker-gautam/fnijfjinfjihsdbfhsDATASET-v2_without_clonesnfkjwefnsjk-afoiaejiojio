//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int frequency;
} WordFrequency;

int compare(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;

    if (word1->frequency > word2->frequency) {
        return -1;
    } else if (word1->frequency < word2->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    char input_line[MAX_WORD_LEN];
    WordFrequency words[MAX_WORDS];
    int num_words = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: input file not found.\n");
        return 1;
    }

    while (fgets(input_line, MAX_WORD_LEN, input_file)!= NULL) {
        char *token = strtok(input_line, ",\n\t\r\f");
        while (token!= NULL) {
            char *word = strtok(token, ",\n\t\r\f");
            if (word!= NULL) {
                int i;
                for (i = 0; i < num_words; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].frequency++;
                        break;
                    }
                }
                if (i == num_words) {
                    strcpy(words[num_words].word, word);
                    words[num_words].frequency = 1;
                    num_words++;
                }
            }
            token = strtok(NULL, ",\n\t\r\f");
        }
    }

    qsort(words, num_words, sizeof(WordFrequency), compare);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    fclose(input_file);

    return 0;
}