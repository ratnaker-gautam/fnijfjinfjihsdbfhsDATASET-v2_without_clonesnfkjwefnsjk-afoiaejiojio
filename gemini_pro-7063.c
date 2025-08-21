//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to remove punctuation from a string
char *remove_punctuation(char *str) {
    int len = strlen(str);
    char *new_str = malloc(len + 1);
    int i, j = 0;
    for (i = 0; i < len; i++) {
        if (!ispunct(str[i])) {
            new_str[j++] = str[i];
        }
    }
    new_str[j] = '\0';
    return new_str;
}

// Function to convert a string to lowercase
char *to_lowercase(char *str) {
    int len = strlen(str);
    char *new_str = malloc(len + 1);
    int i;
    for (i = 0; i < len; i++) {
        new_str[i] = tolower(str[i]);
    }
    new_str[len] = '\0';
    return new_str;
}

// Function to remove stop words from a string
char *remove_stop_words(char *str) {
    char *stop_words[] = {"a", "an", "the", "and", "or", "but", "for", "nor", "of", "on", "at", "by", "from", "in", "into", "out", "over", "under", "with", "to", "from", "up", "down", "left", "right", "here", "there", "when", "where", "why", "how", "is", "am", "are", "was", "were", "be", "been", "being", "have", "has", "had", "having", "do", "does", "did", "doing", "will", "would", "shall", "should", "may", "might", "can", "could", "must", "ought", "he", "she", "it", "they", "we", "you", "I", "me", "my", "mine", "your", "yours", "his", "hers", "its", "theirs", "ours", "mine"};
    int num_stop_words = sizeof(stop_words) / sizeof(char *);
    int len = strlen(str);
    char *new_str = malloc(len + 1);
    int i, j = 0;
    char *word;
    word = strtok(str, " ");
    while (word != NULL) {
        int is_stop_word = 0;
        for (i = 0; i < num_stop_words; i++) {
            if (strcmp(word, stop_words[i]) == 0) {
                is_stop_word = 1;
                break;
            }
        }
        if (!is_stop_word) {
            strcpy(new_str + j, word);
            j += strlen(word);
            new_str[j++] = ' ';
        }
        word = strtok(NULL, " ");
    }
    new_str[j] = '\0';
    return new_str;
}

// Function to summarize a text
char *summarize_text(char *text) {
    text = remove_punctuation(text);
    text = to_lowercase(text);
    text = remove_stop_words(text);
    return text;
}

// Main function
int main() {
    char *text = "This is a sample text to be summarized. It contains some punctuation, stop words, and common words. The goal of the summarizer is to remove all the unnecessary words and phrases from the text and produce a concise and informative summary.";
    char *summary = summarize_text(text);
    printf("Original text:\n%s\n", text);
    printf("Summary:\n%s\n", summary);
    return 0;
}