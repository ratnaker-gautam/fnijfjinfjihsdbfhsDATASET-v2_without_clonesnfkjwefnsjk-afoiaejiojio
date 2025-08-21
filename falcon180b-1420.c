//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORD_LEN 50
#define MAX_SENTENCE_LEN 200
#define MAX_SENTENCES 1000
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

typedef struct {
    int sentenceLength;
    int wordCount;
    WordCount words[MAX_WORDS];
} SentenceCount;

typedef struct {
    int sentenceCount;
    SentenceCount sentences[MAX_SENTENCES];
} TextCount;

void initTextCount(TextCount* tc) {
    tc->sentenceCount = 0;
}

void addSentence(TextCount* tc, char* sentence) {
    if (tc->sentenceCount >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int wordCount = 0;
    WordCount* wc = tc->sentences[tc->sentenceCount].words;

    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        if (strlen(word) > MAX_WORD_LEN) {
            printf("Error: Word length exceeds maximum limit.\n");
            return;
        }

        int i;
        for (i = 0; i < tc->sentenceCount; i++) {
            if (strcmp(word, tc->sentences[i].words[wc->count].word) == 0) {
                wc->count++;
                break;
            }
        }

        if (i == tc->sentenceCount) {
            if (wordCount >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                return;
            }

            strcpy(wc->word, word);
            wc->count = 1;
            wordCount++;
            wc++;
        }

        word = strtok(NULL, " ");
    }

    tc->sentenceCount++;
}

void analyzeSentiment(TextCount* tc) {
    int positiveCount = 0;
    int negativeCount = 0;
    int neutralCount = 0;

    WordCount* wc = tc->sentences[0].words;
    while (wc!= NULL) {
        if (strcmp(wc->word, "happy") == 0 || strcmp(wc->word, "joy") == 0 || strcmp(wc->word, "pleased") == 0) {
            positiveCount += wc->count;
        } else if (strcmp(wc->word, "sad") == 0 || strcmp(wc->word, "anger") == 0 || strcmp(wc->word, "disappointed") == 0) {
            negativeCount += wc->count;
        } else {
            neutralCount += wc->count;
        }

        wc++;
    }

    printf("Sentiment Analysis:\n");
    printf("Positive: %d\n", positiveCount);
    printf("Negative: %d\n", negativeCount);
    printf("Neutral: %d\n", neutralCount);
}

int main() {
    TextCount tc;
    initTextCount(&tc);

    char sentence[MAX_SENTENCE_LEN];
    printf("Enter sentences (type 'done' when finished):\n");

    while (fgets(sentence, MAX_SENTENCE_LEN, stdin)!= NULL) {
        if (strcmp(sentence, "done") == 0) {
            break;
        }

        addSentence(&tc, sentence);
    }

    analyzeSentiment(&tc);

    return 0;
}