//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Text;

void add_sentence(Text* text, const char* sentence) {
    if (text->num_sentences >= MAX_SENTENCES) {
        printf("Error: Too many sentences.\n");
        exit(1);
    }

    int length = strlen(sentence);
    if (length < MIN_SENTENCE_LENGTH) {
        printf("Warning: Sentence is too short.\n");
    }

    strcpy(text->sentences[text->num_sentences].text, sentence);
    text->sentences[text->num_sentences].length = length;
    text->num_sentences++;
}

void summarize_text(Text* text, int num_sentences) {
    if (num_sentences > text->num_sentences) {
        printf("Error: Not enough sentences.\n");
        exit(1);
    }

    int total_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        total_length += text->sentences[i].length;
    }

    char summary[total_length + 1];
    int j = 0;
    for (int i = 0; i < num_sentences; i++) {
        strncat(summary, text->sentences[i].text, text->sentences[i].length);
        j += text->sentences[i].length;
        if (j >= total_length) {
            break;
        }
        strcat(summary, " ");
    }
    summary[total_length] = '\0';

    printf("Summary: %s\n", summary);
}

int main() {
    Text text;
    text.num_sentences = 0;

    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(&text, sentence);
    }

    int num_sentences;
    printf("Enter the number of sentences you want in the summary: ");
    scanf("%d", &num_sentences);

    summarize_text(&text, num_sentences);

    return 0;
}