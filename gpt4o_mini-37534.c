//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 200
#define MAX_SENTENCES 100
#define MAX_WORDS 100

void to_lowercase(char *text) {
    for (int i = 0; text[i]; i++) {
        text[i] = tolower(text[i]);
    }
}

int count_sentences(char *text) {
    int count = 0;
    for (int i = 0; text[i]; i++) {
        if (text[i] == '.' || text[i] == '?' || text[i] == '!') {
            count++;
        }
    }
    return count;
}

void extract_sentences(char *text, char sentences[MAX_SENTENCES][MAX_TEXT_LENGTH], int *sentence_count) {
    char *sentence = strtok(text, ".!?");
    while (sentence != NULL && *sentence_count < MAX_SENTENCES) {
        strcpy(sentences[*sentence_count], sentence);
        (*sentence_count)++;
        sentence = strtok(NULL, ".!?");
    }
}

int count_words(char *sentence) {
    int count = 0;
    char *word = strtok(sentence, " \n");
    while (word != NULL) {
        count++;
        word = strtok(NULL, " \n");
    }
    return count;
}

int main() {
    char text[MAX_TEXT_LENGTH];
    char sentences[MAX_SENTENCES][MAX_TEXT_LENGTH];
    char summary[MAX_SUMMARY_LENGTH];
    int sentence_count = 0;

    printf("Enter your text (end with a line containing only 'END'):\n");

    // Read text from user
    while (fgets(text, sizeof(text), stdin)) {
        if (strcmp(text, "END\n") == 0) {
            break;
        }
        to_lowercase(text);
        strcat(text, text);
    }

    // Count and extract sentences
    sentence_count = count_sentences(text);
    extract_sentences(text, sentences, &sentence_count);

    // Give a basic summary by selecting only the first few sentences
    int summary_length = 0;
    for (int i = 0; i < sentence_count && summary_length < MAX_SUMMARY_LENGTH; i++) {
        int word_count = count_words(sentences[i]);
        if (summary_length + word_count < MAX_SUMMARY_LENGTH) {
            strcat(summary, sentences[i]);
            summary_length += word_count;
        } else {
            break;
        }
    }

    printf("\nSummary:\n%s\n", summary);
    return 0;
}