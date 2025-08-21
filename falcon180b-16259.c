//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 100

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

int main() {

    Sentence sentences[MAX_SENTENCES];
    int numSentences = 0;

    printf("Welcome to the Funny Text Summarizer!\n");
    printf("Please enter some text for summarization:\n");

    char inputText[MAX_SENTENCE_LENGTH];
    fgets(inputText, MAX_SENTENCE_LENGTH, stdin);

    // Split input text into sentences
    char *sentence = strtok(inputText, ".");
    while (sentence!= NULL) {
        if (numSentences >= MAX_SENTENCES) {
            printf("Sorry, you've reached the maximum number of sentences allowed (%d).\n", MAX_SENTENCES);
            break;
        }
        strcpy(sentences[numSentences].sentence, sentence);
        sentences[numSentences].length = strlen(sentence);
        numSentences++;
        sentence = strtok(NULL, ".");
    }

    printf("Now, let's generate a funny summary!\n");

    // Generate funny summary
    char summary[MAX_SENTENCE_LENGTH];
    strcpy(summary, "");
    for (int i = 0; i < numSentences; i++) {
        if (i == 0) {
            strcat(summary, sentences[i].sentence);
        } else {
            strcat(summary, " ");
            strcat(summary, sentences[i].sentence);
        }
    }

    // Replace words with funny alternatives
    strcpy(summary, "");
    char *token = strtok(summary, " ");
    while (token!= NULL) {
        if (strcmp(token, "the") == 0) {
            strcat(summary, "taco");
        } else if (strcmp(token, "a") == 0) {
            strcat(summary, "silly");
        } else if (strcmp(token, "and") == 0) {
            strcat(summary, "also");
        } else {
            strcat(summary, token);
        }
        strcat(summary, " ");
        token = strtok(NULL, " ");
    }

    // Remove trailing space
    strcpy(summary, "");
    strcat(summary, summary);

    printf("Here's your funny summary:\n");
    printf("%s\n", summary);

    return 0;
}