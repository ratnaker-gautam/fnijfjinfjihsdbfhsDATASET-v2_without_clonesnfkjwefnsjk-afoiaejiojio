//Falcon-180B DATASET v1.0 Category: Text processing ; Style: rigorous
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50

struct word_data {
    char word[MAX_WORD_LEN];
    int count;
};

int main() {
    FILE *file;
    char line[1000];
    int line_num = 0;
    struct word_data words[MAX_WORDS];
    int num_words = 0;

    file = fopen("example.txt", "r");

    if (!file) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        line_num++;
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words == MAX_WORDS) {
                    printf("Error: too many unique words.\n");
                    return 1;
                }
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    printf("Line %d has %d words.\n", line_num, num_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s appears %d times.\n", words[i].word, words[i].count);
    }

    return 0;
}