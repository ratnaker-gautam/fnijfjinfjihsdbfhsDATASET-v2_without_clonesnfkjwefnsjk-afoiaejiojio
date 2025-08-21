//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to remove all the punctuations from a string
char *remove_punctuation(char *str) {
    char *new_str = (char *)malloc(strlen(str) + 1);
    int i, j = 0;
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            new_str[j++] = str[i];
        } else if (str[i] >= 'A' && str[i] <= 'Z') {
            new_str[j++] = str[i];
        } else if (str[i] == ' ') {
            new_str[j++] = str[i];
        }
    }
    new_str[j] = '\0';
    return new_str;
}

// Function to count the number of words in a string
int count_words(char *str) {
    int count = 0;
    char *token = strtok(str, " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

// Function to get the top n words from a string
char **get_top_n_words(char *str, int n) {
    char **top_n_words = (char **)malloc(n * sizeof(char *));
    int i, j;
    char *token = strtok(str, " ");
    int *word_counts = (int *)malloc(n * sizeof(int));
    for (i = 0; i < n; i++) {
        word_counts[i] = 0;
    }
    while (token != NULL) {
        for (i = 0; i < n; i++) {
            if (strcmp(token, top_n_words[i]) == 0) {
                word_counts[i]++;
                break;
            }
        }
        if (i == n) {
            top_n_words[i] = token;
            word_counts[i] = 1;
        }
        token = strtok(NULL, " ");
    }
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (word_counts[i] < word_counts[j]) {
                char *temp = top_n_words[i];
                top_n_words[i] = top_n_words[j];
                top_n_words[j] = temp;
                int temp_count = word_counts[i];
                word_counts[i] = word_counts[j];
                word_counts[j] = temp_count;
            }
        }
    }
    return top_n_words;
}

// Function to summarize the text
char *summarize_text(char *text, int n) {
    char *new_text = remove_punctuation(text);
    int word_count = count_words(new_text);
    char **top_n_words = get_top_n_words(new_text, n);
    char *summary = (char *)malloc(1000);
    int i, j, k = 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < word_count; j++) {
            if (strcmp(top_n_words[i], new_text + j) == 0) {
                for (k = j; new_text[k] != ' ' && new_text[k] != '\0'; k++) {
                    summary[k - j] = new_text[k];
                }
                summary[k - j] = ' ';
            }
        }
    }
    summary[k] = '\0';
    return summary;
}

int main() {
    char *text = "This is a sample text to be summarized. This text contains some important information that needs to be extracted. The text also contains some irrelevant information that can be removed. The goal of the summarization is to extract the most important information from the text and present it in a concise and coherent manner.";
    int n = 5;
    char *summary = summarize_text(text, n);
    printf("Summary: %s", summary);
    return 0;
}