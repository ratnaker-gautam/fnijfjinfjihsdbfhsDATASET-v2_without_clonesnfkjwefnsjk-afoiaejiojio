//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_SUMMARY_LENGTH 5

typedef struct {
    char **sentences;
    int count;
} SentenceList;

void free_sentence_list(SentenceList *list) {
    for (int i = 0; i < list->count; ++i) {
        free(list->sentences[i]);
    }
    free(list->sentences);
}

int count_sentences(const char *text) {
    int count = 0;
    const char *p = text;
    while ((p = strchr(p, '.')) != NULL) {
        count++;
        p++; // Move past the '.'
    }
    return count;
}

SentenceList split_into_sentences(const char *text) {
    SentenceList list;
    list.count = count_sentences(text);
    list.sentences = malloc(sizeof(char *) * list.count);

    const char *start = text;
    int index = 0;
    while (*start) {
        const char *end = strchr(start, '.');
        if (end == NULL) break;

        int length = end - start + 1; // +1 to include the '.'
        list.sentences[index] = malloc(length + 1);
        strncpy(list.sentences[index], start, length);
        list.sentences[index][length] = '\0'; // Null-terminate

        start = end + 1; // Move past the '.'
        index++;
    }

    return list;
}

void summarize_text(SentenceList *list) {
    printf("Summary of the text:\n");
    for (int i = 0; i < (list->count < MAX_SUMMARY_LENGTH ? list->count : MAX_SUMMARY_LENGTH); ++i) {
        printf("%s\n", list->sentences[i]);
    }
}

int main() {
    char text[MAX_LINE_LENGTH];

    printf("Enter a block of text (end with EOF):\n");
    size_t len = 0;
    while ((fgets(text + len, sizeof(text) - len, stdin)) != NULL) {
        len += strlen(text + len);
        if (len >= MAX_LINE_LENGTH) {
            fprintf(stderr, "Input exceeds maximum length of %d characters.\n", MAX_LINE_LENGTH);
            return 1;
        }
    }

    // Remove extra newline if present
    if (text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }

    // Create a list of sentences from the input text
    SentenceList sentences = split_into_sentences(text);

    // Summarize the text
    summarize_text(&sentences);

    // Free allocated memory
    free_sentence_list(&sentences);

    return 0;
}