//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define SUMMARY_LENGTH 100

typedef struct {
    char *sentence;
    int length;
} Sentence;

typedef struct {
    Sentence *sentences;
    int num_sentences;
} Text;

void add_sentence(Text *text, char *sentence) {
    text->num_sentences++;
    text->sentences = realloc(text->sentences, sizeof(Sentence) * text->num_sentences);
    text->sentences[text->num_sentences - 1].sentence = strdup(sentence);
    text->sentences[text->num_sentences - 1].length = strlen(sentence);
}

void generate_summary(Text *text, char *summary) {
    int total_length = 0;
    int num_sentences_in_summary = 0;
    int i = 0;

    while (total_length < SUMMARY_LENGTH && num_sentences_in_summary < text->num_sentences) {
        if (text->sentences[i].length > 0) {
            if (total_length + text->sentences[i].length <= SUMMARY_LENGTH) {
                strncat(summary, text->sentences[i].sentence, text->sentences[i].length);
                total_length += text->sentences[i].length;
                num_sentences_in_summary++;
            }
        }
        i++;
    }

    summary[total_length] = '\0';
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    char summary[SUMMARY_LENGTH];
    Text text = {0};

    printf("Enter a surrealist text:\n");
    fgets(input, MAX_SENTENCE_LENGTH, stdin);

    char *token = strtok(input, " \n\r\t,.?!;:");
    while (token!= NULL) {
        add_sentence(&text, token);
        token = strtok(NULL, " \n\r\t,.?!;:");
    }

    generate_summary(&text, summary);

    printf("Summary:\n%s\n", summary);

    return 0;
}