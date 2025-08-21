//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define NUM_WORDS 10

char *words[NUM_WORDS] = {"happy", "sad", "good", "bad", "love", "angry", "excited", "calm", "positive", "negative"};
int wordLength[NUM_WORDS];

int isWord(char *str, int start, int length) {
    if (length > MAX_WORD_LENGTH)
        return 0;

    if (strncmp(&str[start], words[length - 1], length) == 0)
        return length;

    return 0;
}

int analyzeSentiment(char *str, int index, int *score) {
    int i, len, tempScore;

    if (*str == '\0') {
        *score = index * 10;
        return 0;
    }

    len = isWord(str, 0, 0);
    if (len > 0) {
        tempScore = (len <= 5) ? 5 : -5;
        analyzeSentiment(str + len, index + 1, score + tempScore);
    } else {
        for (i = 0; i < NUM_WORDS; i++) {
            if (strstr(str, words[i]) != NULL) {
                analyzeSentiment(str + strlen(words[i]), index + 1, score + (strlen(words[i]) <= 5 ? 5 : -5));
                return;
            }
        }

        *str++ = '\0';
        analyzeSentiment(str, index + 1, score);
    }
}

int main() {
    char str[100];
    int score = 0;

    printf("Enter a sentence: ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';

    analyzeSentiment(str, 0, &score);

    printf("Sentiment score: %d\n", score);

    return 0;
}