//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    const Word *wordA = a;
    const Word *wordB = b;
    return strcmp(wordA->word, wordB->word);
}

void countWords(char *text, Word *words) {
    int i, j, k;
    char word[MAX_WORD_LENGTH];
    for (i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            word[0] = tolower(text[i]);
            j = 1;
            while (i < strlen(text) && isalnum(text[i])) {
                if (j < MAX_WORD_LENGTH - 1) {
                    word[j] = tolower(text[i]);
                    i++;
                    j++;
                }
            }
            word[j] = '\0';
            for (k = 0; k < MAX_WORDS; k++) {
                if (strcmp(word, words[k].word) == 0) {
                    words[k].count++;
                    break;
                }
            }
            if (k == MAX_WORDS) {
                strcpy(words[k].word, word);
                words[k].count = 1;
            }
        }
    }
}

int isSpam(Word *words) {
    int i, spamCount = 0;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            if (strcmp(words[i].word, "free") == 0 || strcmp(words[i].word, "guarantee") == 0 || strcmp(words[i].word, "opportunity") == 0 || strcmp(words[i].word, "earn") == 0 || strcmp(words[i].word, "money") == 0) {
                spamCount++;
            }
        }
    }
    return spamCount >= 3;
}

int main() {
    FILE *file;
    char text[MAX_WORD_LENGTH * 1000];
    Word words[MAX_WORDS];
    int i, j, spam;

    file = fopen("text.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(text, sizeof(text), file)!= NULL) {
        countWords(text, words);
    }

    for (i = 0; i < MAX_WORDS; i++) {
        qsort(words, MAX_WORDS, sizeof(Word), compareWords);
    }

    spam = isSpam(words);

    if (spam) {
        printf("The text is spam.\n");
    } else {
        printf("The text is not spam.\n");
    }

    return 0;
}