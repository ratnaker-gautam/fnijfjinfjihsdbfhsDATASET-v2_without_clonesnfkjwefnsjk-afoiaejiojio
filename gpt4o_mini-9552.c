//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 300
#define MAX_SENTENCES 100
#define MAX_WORDS 50

typedef struct Sentence {
    char text[MAX_TEXT_LENGTH];
    int word_count;
} Sentence;

void to_lowercase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int count_words(const char* str) {
    int count = 0;
    char* token;
    char* str_copy = strdup(str);
    token = strtok(str_copy, " \t\n");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " \t\n");
    }
    free(str_copy);
    return count;
}

void split_into_sentences(const char* text, Sentence sentences[MAX_SENTENCES], int* sentence_count) {
    const char* delim = ".!?";
    char* text_copy = strdup(text);
    char* token = strtok(text_copy, delim);
    *sentence_count = 0;

    while (token != NULL) {
        strcpy(sentences[*sentence_count].text, token);
        sentences[*sentence_count].word_count = count_words(token);
        (*sentence_count)++;
        token = strtok(NULL, delim);
    }
    free(text_copy);
}

int compare_sentences(const void* a, const void* b) {
    return ((Sentence*)b)->word_count - ((Sentence*)a)->word_count;
}

void summarize_text(Sentence sentences[MAX_SENTENCES], int sentence_count, char* summary) {
    qsort(sentences, sentence_count, sizeof(Sentence), compare_sentences);
    int summary_length = 0;
    
    for (int i = 0; i < sentence_count; i++) {
        if (summary_length + strlen(sentences[i].text) < MAX_SUMMARY_LENGTH) {
            strcat(summary, sentences[i].text);
            strcat(summary, ". ");
            summary_length += strlen(sentences[i].text) + 2; // 2 for the ". "
        } else {
            break;
        }
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    Sentence sentences[MAX_SENTENCES];
    int sentence_count;
    char summary[MAX_SUMMARY_LENGTH] = "";

    printf("Enter your text (end with a single dot '.'): \n");
    fgets(text, MAX_TEXT_LENGTH, stdin);
    
    // Remove the trailing newline character
    text[strcspn(text, "\n")] = 0;
    
    // Process until a single dot is entered
    if (strcmp(text, ".") == 0) {
        printf("No text entered for summarization.\n");
        return 0;
    }
    
    // Convert text to lowercase
    to_lowercase(text);
    
    // Split text into sentences
    split_into_sentences(text, sentences, &sentence_count);
    
    // Create summary
    summarize_text(sentences, sentence_count, summary);
    
    // Output the summary
    printf("Summary:\n%s\n", summary);
    
    return 0;
}