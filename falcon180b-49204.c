//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define SUMMARY_LENGTH 100

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Text;

void add_sentence(Text* text, char* sentence) {
    if (text->num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }
    strncpy(text->sentences[text->num_sentences].sentence, sentence, MAX_SENTENCE_LENGTH);
    text->sentences[text->num_sentences].length = strlen(sentence);
    text->num_sentences++;
}

void summarize(Text* text, char* summary) {
    int total_length = 0;
    int num_sentences = 0;
    int i;
    for (i = 0; i < text->num_sentences; i++) {
        total_length += text->sentences[i].length;
        if (total_length > SUMMARY_LENGTH) {
            break;
        }
        num_sentences++;
    }
    if (num_sentences == 0) {
        strcpy(summary, "No sentences found.");
    } else {
        int avg_length = total_length / num_sentences;
        int j;
        for (j = 0; j < num_sentences; j++) {
            if (text->sentences[j].length <= avg_length) {
                strncat(summary, text->sentences[j].sentence, SUMMARY_LENGTH - strlen(summary) - 1);
                summary[SUMMARY_LENGTH - 1] = '.';
                summary[SUMMARY_LENGTH] = '\0';
            }
        }
    }
}

int main() {
    Text text;
    text.num_sentences = 0;
    char input[MAX_SENTENCE_LENGTH];
    char summary[SUMMARY_LENGTH];
    while (1) {
        printf("Enter a sentence or type 'done' to summarize:\n");
        scanf("%s", input);
        if (strcmp(input, "done") == 0) {
            break;
        }
        add_sentence(&text, input);
    }
    summarize(&text, summary);
    printf("Summary:\n%s\n", summary);
    return 0;
}