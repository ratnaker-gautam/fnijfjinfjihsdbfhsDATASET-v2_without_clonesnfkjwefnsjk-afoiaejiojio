//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_SENTENCES 100
#define MAX_SENTENCE_LENGTH 256

// Function to check if a character is a punctuation that indicates the end of a sentence.
int is_end_of_sentence(char c) {
    return (c == '.' || c == '!' || c == '?');
}

// Function to summarize a romantic passage.
void summarize_passage(char *text, char summary[MAX_SENTENCES][MAX_SENTENCE_LENGTH], int *summary_count) {
    char *sentence = strtok(text, ""); // Use space as a delimiter to split sentences
    while (sentence != NULL) {
        // Rhetorically filter sentences that are significant
        if (strstr(sentence, "love") || strstr(sentence, "heart") || strstr(sentence, "kiss") || 
            strstr(sentence, "dream") || strstr(sentence, "eternal")) {
            strcpy(summary[*summary_count], sentence);
            (*summary_count)++;
        }
        sentence = strtok(NULL, ""); // Move to the next sentence
    }
}

// Function to read a passage from the user.
void read_passage(char *passage) {
    printf("Pour your heart on this page, dear lover:\n");
    fgets(passage, MAX_TEXT_LENGTH, stdin);
}

// Function to display the summary.
void display_summary(char summary[MAX_SENTENCES][MAX_SENTENCE_LENGTH], int summary_count) {
    printf("\nYour Romantic Summary:\n");
    for (int i = 0; i < summary_count; i++) {
        printf("• %s\n", summary[i]);
    }
}

int main() {
    char passage[MAX_TEXT_LENGTH];
    char summary[MAX_SENTENCES][MAX_SENTENCE_LENGTH];
    int summary_count = 0;

    read_passage(passage);

    // Call the summarize function to extract meaningful sentences
    summarize_passage(passage, summary, &summary_count);

    if (summary_count > 0) {
        display_summary(summary, summary_count);
    } else {
        printf("Oh! It seems your passage lacks the sweet whispers of romance.\n");
    }

    return 0;
}