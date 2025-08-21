//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000
#define MAX_SENTENCES 100
#define MAX_WORDS 100

typedef struct {
    char sentences[MAX_SENTENCES][MAX_LENGTH];
    int count;
} Text;

Text text;

// Function to read the text from the user
void read_text() {
    printf("Enter your text (end with a single dot on a new line):\n");
    text.count = 0;
    
    char line[MAX_LENGTH];
    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strcmp(line, ".\n") == 0 || text.count >= MAX_SENTENCES) {
            break;
        }
        strcpy(text.sentences[text.count++], line);
    }
}

// Function to split a sentence into words
int split_sentence(char *sentence, char words[MAX_WORDS][MAX_LENGTH]) {
    int count = 0;
    char *token = strtok(sentence, " \n");
    while (token != NULL && count < MAX_WORDS) {
        strcpy(words[count++], token);
        token = strtok(NULL, " \n");
    }
    return count;
}

// Function to summarize the text
void summarize_text() {
    int total_words = 0;
    char words[MAX_WORDS][MAX_LENGTH];
    
    for (int i = 0; i < text.count; i++) {
        total_words += split_sentence(text.sentences[i], words);
    }
    
    int summary_length = total_words / 3; // A third of the words for the summary
    printf("\nSummary:\n");

    // Add a simple logic to choose sentences based on a pseudo-random factor
    for (int i = 0; i < text.count && summary_length > 0; i++) {
        if (rand() % 2 == 0) { // Randomly include some sentences
            printf("%s", text.sentences[i]);
            summary_length -= split_sentence(text.sentences[i], words);
        }
    }

    if (summary_length > 0) {
        printf("\n\nCould not summarize all content. Remaining words need more magic!\n");
    }
}

// Main function
int main() {
    srand((unsigned int)time(NULL)); // Initialize random seed
    read_text();
    summarize_text();
    return 0;
}