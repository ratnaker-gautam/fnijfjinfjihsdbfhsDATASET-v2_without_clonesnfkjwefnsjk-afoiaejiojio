//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000000
#define WORD_LENGTH 10

typedef struct {
    char word[WORD_LENGTH+1];
    int count;
} Word;

int main() {
    FILE *file;
    char line[1024];
    Word words[MAX_WORDS];
    int num_words = 0;
    int i;

    if ((file = fopen("spam.txt", "r")) == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    exit(1);
                }
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}