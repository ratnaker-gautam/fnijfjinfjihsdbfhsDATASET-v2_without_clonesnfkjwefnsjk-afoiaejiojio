//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LEN 50

typedef struct Word {
    char word[WORD_LEN];
    int score;
} Word;

Word dictionary[MAX_WORDS];
int num_words = 0;

void load_dictionary(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, "Error: Could not open dictionary file.\n");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        char *word = strtok(line, " \t\n\r,\";:");
        if (!word) continue;

        int i;
        for (i = 0; i < num_words; i++) {
            if (strcasecmp(word, dictionary[i].word) == 0) break;
        }

        if (i < num_words) continue; // already in the dictionary

        strcpy(dictionary[num_words].word, word);
        num_words++;
    }

    fclose(fp);
}

int analyze_sentiment(const char *text) {
    int num_pos = 0;
    int num_neg = 0;

    char *word = strtok(strdup(text), " .,\"\':;?!-_,()");
    while (word) {
        for (int i = 0; i < num_words; i++) {
            if (strcasecmp(word, dictionary[i].word) == 0) {
                if (dictionary[i].score > 0) num_pos++;
                else if (dictionary[i].score < 0) num_neg++;
                break;
            }
        }

        word = strtok(NULL, " .,\"\':;?!-_,()");
    }

    return num_pos - num_neg;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <text>\n", argv[0]);
        exit(1);
    }

    load_dictionary("dictionary.txt");

    const char *text = argv[1];
    int sentiment = analyze_sentiment(text);

    printf("Sentiment analysis result: %s\n", sentiment > 0 ? "Positive" : sentiment < 0 ? "Negative" : "Neutral");

    return 0;
}