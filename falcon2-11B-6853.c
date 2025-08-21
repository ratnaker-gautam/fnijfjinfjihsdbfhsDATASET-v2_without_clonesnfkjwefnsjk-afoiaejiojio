//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_SENTENCES 100

typedef struct {
    char* word;
    int frequency;
} word_t;

typedef struct {
    char* sentence;
    int frequency;
} sentence_t;

typedef struct {
    char* summary;
    int length;
} summary_t;

int count_words(char* sentence, word_t* words) {
    int count = 0;
    char* token = strtok(sentence, " \t\n");
    while (token!= NULL) {
        for (int i = 0; i < MAX_WORDS; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].frequency++;
                count++;
                break;
            }
        }
        token = strtok(NULL, " \t\n");
    }
    return count;
}

int count_sentences(char* text, sentence_t* sentences) {
    int count = 0;
    char* token = strtok(text, " \n");
    while (token!= NULL) {
        char* sentence = strtok(NULL, " \n");
        for (int i = 0; i < MAX_SENTENCES; i++) {
            if (strcmp(sentence, sentences[i].sentence) == 0) {
                sentences[i].frequency++;
                count++;
                break;
            }
        }
        token = strtok(NULL, " \n");
    }
    return count;
}

int main() {
    char* text = "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.";

    word_t words[MAX_WORDS];
    sentence_t sentences[MAX_SENTENCES];

    int word_count = count_words(text, words);
    int sentence_count = count_sentences(text, sentences);

    printf("Word count: %d\n", word_count);
    printf("Sentence count: %d\n", sentence_count);

    summary_t summary;
    summary.summary = (char*)malloc(strlen(text) * sizeof(char));
    summary.length = 0;

    int i = 0;
    int j = 0;

    while (i < MAX_WORDS && j < MAX_SENTENCES) {
        if (words[i].frequency >= sentences[j].frequency) {
            strcat(summary.summary, words[i].word);
            summary.length++;
            i++;
        } else {
            strcat(summary.summary, sentences[j].sentence);
            summary.length++;
            j++;
        }
    }

    if (i < MAX_WORDS) {
        while (j < MAX_SENTENCES) {
            strcat(summary.summary, sentences[j].sentence);
            summary.length++;
            j++;
        }
    }

    if (j < MAX_SENTENCES) {
        while (i < MAX_WORDS) {
            strcat(summary.summary, words[i].word);
            summary.length++;
            i++;
        }
    }

    printf("Summary: %s\n", summary.summary);

    return 0;
}