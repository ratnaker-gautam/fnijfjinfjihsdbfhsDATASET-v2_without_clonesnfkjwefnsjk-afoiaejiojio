//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20

struct Word {
    char *word;
    int count;
};

int compareWords(const void *a, const void *b) {
    struct Word *wordA = (struct Word *)a;
    struct Word *wordB = (struct Word *)b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char *line, struct Word *words) {
    char *word = strtok(line, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORD_LEN; i++) {
            if (isalpha(word[i])) {
                break;
            }
        }
        if (i > 0) {
            int j;
            for (j = 0; j < MAX_WORDS; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].count++;
                    break;
                }
            }
            if (j == MAX_WORDS) {
                struct Word newWord = {word, 1};
                qsort(words, MAX_WORDS, sizeof(struct Word), compareWords);
                words[MAX_WORDS - 1] = newWord;
            }
        }
        word = strtok(NULL, " ");
    }
}

int main() {
    FILE *file;
    char line[100];
    struct Word words[MAX_WORDS];

    file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    int i = 0;
    while (fgets(line, 100, file)!= NULL) {
        countWords(line, words);
        i++;
    }

    fclose(file);

    printf("Top 10 most frequent words:\n");
    for (i = 0; i < MAX_WORDS && words[i].count > 0; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}