//MISTRAL-7B DATASET v1.0 Category: Text Summarizer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_LENGTH 50

typedef struct {
    char word[MAX_LENGTH];
    int count;
} word_t;

void toLower(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; ++i) {
        str[i] = tolower(str[i]);
    }
}

int isStopWord(char *word) {
    static const char *stop_words[] = {
        "a", "an", "and", "are", "as", "at", "be", "but", "by", "for", "from",
        "has", "he", "in", "is", "it", "its", "of", "on", "or", "per", "the",
        "to", "was", "were", "what", "when", "where", "who", "why", "will", "with"};

    for (int i = 0; i < sizeof(stop_words) / sizeof(char *); ++i) {
        if (strcmp(word, stop_words[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

void processText(char *text) {
    word_t words[MAX_WORDS];
    int num_words = 0;

    toLower(text);
    char *token = strtok(text, " .,?!");

    while (token != NULL) {
        int found = 0;

        for (int i = 0; i < num_words; ++i) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        if (!found) {
            if (num_words >= MAX_WORDS) {
                printf("Warning: Max number of words reached.\n");
                break;
            }

            strcpy(words[num_words++].word, token);
            words[num_words - 1].count = 1;
        }

        token = strtok(NULL, " .,?!");
    }

    printf("Summary:\n");

    for (int i = 0; i < num_words && i < 10; ++i) {
        printf("%s (%d)\n", words[i].word, words[i].count);
    }
}

int main() {
    char medieval_text[1024] = "In a faraway land, in the mystic forests of Eldoria, there lived a humble knight named Sir Galahad. His heart was pure, and his deeds were noble. One sunny morning, he rode towards the majestic Castle of Camelot, carrying a precious artifact, the Holy Grail. Along the way, he met many trials and tribulations, but his faith never wavered. He arrived at the castle, where he joined the noble round table, feasting and celebrating the arrival of the Holy Grail.";

    processText(medieval_text);

    return 0;
}