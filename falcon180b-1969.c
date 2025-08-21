//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    const Word *w1 = a;
    const Word *w2 = b;
    return strcmp(w1->word, w2->word);
}

int readWordsFromFile(FILE *file, Word *words) {
    char line[MAX_WORD_LENGTH];
    char *word;
    int count = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)) {
        word = line;
        while ((word = strtok(word, " "))!= NULL) {
            if (count >= MAX_WORDS) {
                printf("Error: too many words\n");
                return 1;
            }
            strcpy(words[count].word, word);
            words[count].count = 0;
            count++;
        }
    }

    qsort(words, count, sizeof(Word), compareWords);
    return 0;
}

int isSpam(const char *subject, const Word *words, int count) {
    int i, j;
    int spamScore = 0;

    for (i = 0; i < count; i++) {
        for (j = 0; j < strlen(subject); j++) {
            if (tolower(subject[j]) == tolower(words[i].word[0])) {
                spamScore += words[i].count;
                break;
            }
        }
    }

    return spamScore > 0;
}

int main(int argc, char *argv[]) {
    FILE *file;
    Word words[MAX_WORDS];
    char subject[MAX_WORD_LENGTH];

    if (argc < 3) {
        printf("Usage: %s <spam_words_file> <subject>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: cannot open spam words file\n");
        return 1;
    }

    if (readWordsFromFile(file, words)!= 0) {
        return 1;
    }

    fclose(file);

    strcpy(subject, argv[2]);

    if (isSpam(subject, words, readWordsFromFile(file, words))) {
        printf("Spam detected\n");
    } else {
        printf("No spam detected\n");
    }

    return 0;
}