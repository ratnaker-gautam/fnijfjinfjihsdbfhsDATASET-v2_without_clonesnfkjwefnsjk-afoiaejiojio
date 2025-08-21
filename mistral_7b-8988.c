//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

struct Word {
    char word[WORD_LENGTH];
    int sentiment_score;
};

struct Word dictionary[MAX_WORDS];

void load_dictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Unable to open dictionary file.\n");
        exit(1);
    }

    int index = 0;
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \t\n\r,\";:");
        if (token == NULL) continue;

        strcpy(dictionary[index].word, token);
        dictionary[index].sentiment_score = 0;

        index++;
    }

    fclose(file);
}

int analyze_sentiment(const char *text) {
    int num_words = 0;
    int total_score = 0;

    for (int i = 0; i < MAX_WORDS; i++) {
        int pos = strcspn(text, " ");
        if (pos > 0 && strlen(text) - pos >= WORD_LENGTH) {
            strncpy(dictionary[i].word, text, WORD_LENGTH);
            dictionary[i].word[WORD_LENGTH - 1] = '\0';

            if (strcasecmp(dictionary[i].word, text) == 0) {
                num_words++;
                total_score += dictionary[i].sentiment_score;
            }

            strcpy(text, text + pos + 1);
        } else if (num_words > 0) {
            break;
        }
    }

    if (num_words > 0) {
        double avg_score = (double) total_score / num_words;
        return (int) (avg_score + 0.5);
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <text>\n", argv[0]);
        return 1;
    }

    load_dictionary("dictionary.txt");

    const char *text = argv[1];
    int sentiment_score = analyze_sentiment(text);

    printf("Sentiment score: %d\n", sentiment_score);

    return 0;
}