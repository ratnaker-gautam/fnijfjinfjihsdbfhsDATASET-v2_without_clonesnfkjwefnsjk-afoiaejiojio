//Code Llama-13B DATASET v1.0 Category: Text Summarizer ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_SUMMARY_LENGTH 200

struct Sentence {
    char* text;
    int length;
    int score;
};

struct Sentence* get_sentences(char* text) {
    int length = strlen(text);
    struct Sentence* sentences = malloc(length * sizeof(struct Sentence));
    int num_sentences = 0;
    int start = 0;
    for (int i = 0; i < length; i++) {
        if (text[i] == '.' || text[i] == '!' || text[i] == '?') {
            sentences[num_sentences].text = malloc(i - start + 1);
            strncpy(sentences[num_sentences].text, text + start, i - start);
            sentences[num_sentences].text[i - start] = '\0';
            sentences[num_sentences].length = i - start;
            sentences[num_sentences].score = 0;
            num_sentences++;
            start = i + 1;
        }
    }
    return sentences;
}

int get_score(char* sentence) {
    int score = 0;
    for (int i = 0; i < strlen(sentence); i++) {
        if (isalpha(sentence[i])) {
            score++;
        }
    }
    return score;
}

char* summarize(char* text, int length) {
    struct Sentence* sentences = get_sentences(text);
    int num_sentences = 0;
    for (int i = 0; i < length; i++) {
        if (sentences[i].score > 0) {
            num_sentences++;
        }
    }
    int summary_length = num_sentences > MAX_SUMMARY_LENGTH ? MAX_SUMMARY_LENGTH : num_sentences;
    char* summary = malloc(summary_length * MAX_LINE_LENGTH);
    int offset = 0;
    for (int i = 0; i < length; i++) {
        if (sentences[i].score > 0) {
            strncpy(summary + offset, sentences[i].text, sentences[i].length);
            offset += sentences[i].length;
            summary[offset++] = '.';
            summary[offset++] = ' ';
        }
    }
    summary[offset] = '\0';
    return summary;
}

int main() {
    char* text = "This is a sample text. It has multiple sentences. Each sentence has a score based on the number of characters. The summary will be the first 200 sentences with a score greater than 0.";
    char* summary = summarize(text, strlen(text));
    printf("%s\n", summary);
    return 0;
}