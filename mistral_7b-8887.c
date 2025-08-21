//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLower(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int calculateEntropy(int freq[], int total) {
    double entropy = 0.0;
    for (int i = 0; i < 26; i++) {
        double p = (double)freq[i] / (double)total;
        entropy -= p * log2(p);
    }
    return (int)round(entropy * -1 * 10000);
}

void calculateSentiment(char *text) {
    int alphabet[26];
    memset(alphabet, 0, sizeof(alphabet));

    int total = 0;
    int wordIndex = 0;
    Word words[MAX_WORDS];

    char word[WORD_LENGTH];
    char *token = strtok(text, " .,!?");

    while (token != NULL) {
        toLower(token);
        int len = strlen(token);

        if (len > 0 && len < WORD_LENGTH) {
            strcpy(words[wordIndex].word, token);
            words[wordIndex].count++;
            wordIndex++;

            for (int i = 0; i < strlen(token); i++) {
                alphabet[token[i] - 'a']++;
            }
            total++;
        }

        token = strtok(NULL, " .,!?");
    }

    int entropyOfText = calculateEntropy(alphabet, total);

    for (int i = 0; i < wordIndex; i++) {
        int entropyOfWord = calculateEntropy(words[i].count * (alphabet[(int)words[i].word[0] - 'a']), words[i].count);

        double sentiment = (double)(entropyOfText - entropyOfWord) / entropyOfText * 100.0;

        printf("%s: %.2f%% positive sentiment\n", words[i].word, sentiment);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <text file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char text[1024];
    fgets(text, sizeof(text), file);
    fclose(file);

    calculateSentiment(text);

    return 0;
}