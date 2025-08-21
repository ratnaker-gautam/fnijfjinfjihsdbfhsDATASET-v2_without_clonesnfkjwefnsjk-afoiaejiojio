//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define SENTENCE_DELIMITER " "
#define SENTENCE_DELIMITER_LENGTH 1
#define SUMMARY_LENGTH 50
#define SUMMARY_DELIMITER " "
#define SUMMARY_DELIMITER_LENGTH 1

typedef struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct summary {
    char text[SUMMARY_LENGTH];
    int length;
} Summary;

int sentence_count = 0;
Sentence sentences[100];

int main() {
    char input_text[1000];
    char *token;
    int i = 0;

    printf("Enter the text to summarize:\n");
    fgets(input_text, 1000, stdin);

    token = strtok(input_text, SENTENCE_DELIMITER);
    while (token!= NULL) {
        if (sentence_count < 100) {
            strcpy(sentences[sentence_count].text, token);
            sentences[sentence_count].length = strlen(token);
            sentence_count++;
        }
        token = strtok(NULL, SENTENCE_DELIMITER);
    }

    Summary summary;
    summary.length = 0;

    for (i = 0; i < sentence_count; i++) {
        if (summary.length + sentences[i].length + SUMMARY_DELIMITER_LENGTH <= SUMMARY_LENGTH) {
            strcat(summary.text, sentences[i].text);
            strcat(summary.text, SUMMARY_DELIMITER);
            summary.length += sentences[i].length + SUMMARY_DELIMITER_LENGTH;
        }
    }

    printf("Summary:\n%s\n", summary.text);

    return 0;
}