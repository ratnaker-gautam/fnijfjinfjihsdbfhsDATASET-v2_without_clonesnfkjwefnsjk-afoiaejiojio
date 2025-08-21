//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_SIZE 2048
#define MAX_SENTENCES 100
#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20

// Structure to hold sentence data
typedef struct {
    char sentence[MAX_TEXT_SIZE];
    int word_count;
} Sentence;

// Function to split text into sentences
int splitIntoSentences(const char *text, Sentence *sentences) {
    int index = 0;
    const char *delimiter = ".!?";
    char *text_copy = strdup(text);
    char *token = strtok(text_copy, delimiter);
    
    while (token != NULL && index < MAX_SENTENCES) {
        strcpy(sentences[index].sentence, token);
        sentences[index].word_count = 0;
        char *word_token = strtok(token, " ");
        while (word_token != NULL) {
            sentences[index].word_count++;
            word_token = strtok(NULL, " ");
        }
        index++;
        token = strtok(NULL, delimiter);
    }
    
    free(text_copy);
    return index;
}

// Function to sort sentences based on word count
void sortSentences(Sentence *sentences, int count) {
    for(int i = 0; i < count - 1; i++) {
        for(int j = 0; j < count - i - 1; j++) {
            if(sentences[j].word_count < sentences[j + 1].word_count) {
                Sentence temp = sentences[j];
                sentences[j] = sentences[j + 1];
                sentences[j + 1] = temp;
            }
        }
    }
}

// Function to summarize the text
void summarizeText(Sentence *sentences, int count, int summary_length) {
    printf("\n--- Summary ---\n");
    for(int i = 0; i < summary_length && i < count; i++) {
        printf("%s. ", sentences[i].sentence);
    }
    printf("\n");
}

int main() {
    char text[MAX_TEXT_SIZE];

    printf("Enter the text to summarize (max %d characters). Type 'END' to finish input:\n", MAX_TEXT_SIZE);
    strcpy(text, "");
    
    // Read multiple lines of text
    while (1) {
        char line[MAX_TEXT_SIZE];
        fgets(line, sizeof(line), stdin);
        if (strncmp(line, "END", 3) == 0) {
            break;
        }
        strcat(text, line);
    }

    // Split text into sentences
    Sentence sentences[MAX_SENTENCES];
    int sentence_count = splitIntoSentences(text, sentences);
    
    // Sort sentences by word count
    sortSentences(sentences, sentence_count);
    
    // Ask user for summary length
    int summary_length;
    printf("\nHow many sentences would you like in your summary? (Max: %d): ", MAX_SENTENCES);
    scanf("%d", &summary_length);

    // Print the summary
    summarizeText(sentences, sentence_count, summary_length);

    return 0;
}