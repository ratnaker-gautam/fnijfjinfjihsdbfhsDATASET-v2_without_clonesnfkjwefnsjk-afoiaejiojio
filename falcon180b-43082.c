//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int numWords;
    double probSpam;
} SpamDetector;

void initSpamDetector(SpamDetector *detector) {
    detector->numWords = 0;
    detector->probSpam = 0.5;
    for (int i = 0; i < MAX_WORDS; i++) {
        detector->words[i].count = 0;
    }
}

void trainSpamDetector(SpamDetector *detector, char *filename) {
    FILE *file = fopen(filename, "r");
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        if (detector->numWords >= MAX_WORDS) {
            break;
        }
        Word *w = &detector->words[detector->numWords];
        strcpy(w->word, word);
        w->count = 1;
        detector->numWords++;
    }
    fclose(file);
}

double getSpamProbability(SpamDetector *detector, char *text) {
    int numSpamWords = 0;
    for (int i = 0; i < detector->numWords; i++) {
        Word w = detector->words[i];
        char *p = strtok(text, " ");
        while (p!= NULL) {
            if (tolower(p[0]) == tolower(w.word[0]) && strlen(p) == strlen(w.word)) {
                numSpamWords++;
                break;
            }
            p = strtok(NULL, " ");
        }
    }
    return (double)numSpamWords / strlen(text);
}

int isSpam(SpamDetector *detector, char *text) {
    double prob = getSpamProbability(detector, text);
    return prob >= detector->probSpam;
}

int main() {
    SpamDetector detector;
    initSpamDetector(&detector);
    trainSpamDetector(&detector, "spam.txt");
    char input[1000];
    while (fgets(input, 1000, stdin)!= NULL) {
        if (isSpam(&detector, input)) {
            printf("Spam\n");
        } else {
            printf("Not spam\n");
        }
    }
    return 0;
}