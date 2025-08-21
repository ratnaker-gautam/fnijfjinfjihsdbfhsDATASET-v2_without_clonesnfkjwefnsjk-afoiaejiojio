//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i, j, k, word_count = 0;
    WordCount words[MAX_WORDS];

    memset(words, 0, sizeof(WordCount) * MAX_WORDS);

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, file)!= NULL) {
        for (i = 0; i < strlen(sentence); i++) {
            if (isspace(sentence[i])) {
                word[k] = '\0';
                for (j = 0; j < strlen(word); j++) {
                    word[j] = tolower(word[j]);
                }
                if (strlen(word) > 0) {
                    for (j = 0; j < word_count; j++) {
                        if (strcmp(words[j].word, word) == 0) {
                            words[j].count++;
                            break;
                        }
                    }
                    if (j == word_count) {
                        strcpy(words[word_count].word, word);
                        words[word_count].count = 1;
                        word_count++;
                    }
                }
                k = 0;
            } else {
                word[k++] = sentence[i];
            }
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}