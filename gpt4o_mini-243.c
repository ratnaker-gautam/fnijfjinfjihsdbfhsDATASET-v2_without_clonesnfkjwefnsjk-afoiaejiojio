//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_SIZE 1000
#define MAX_SUMMARY_SIZE 200

typedef struct {
    char sentence[MAX_TEXT_SIZE];
    int score;
} Sentence;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int count_words(const char *str) {
    int count = 0;
    int in_word = 0;
    
    while (*str) {
        if (isspace(*str)) {
            in_word = 0;
        } else if (in_word == 0) {
            in_word = 1;
            count++;
        }
        str++;
    }
    
    return count;
}

int word_frequency(const char *text, const char *word) {
    int frequency = 0;
    char *temp_text = strdup(text);
    char *token = strtok(temp_text, " .,?!;:");
    
    while (token != NULL) {
        if (strcasecmp(token, word) == 0) {
            frequency++;
        }
        token = strtok(NULL, " .,?!;:");
    }
    
    free(temp_text);
    return frequency;
}

void summarize_text(const char *text, char *summary) {
    Sentence sentences[MAX_TEXT_SIZE];
    int total_sentences = 0;

    char *text_copy = strdup(text);
    char *sentence_token = strtok(text_copy, ".!?");

    while (sentence_token != NULL) {
        strcpy(sentences[total_sentences].sentence, sentence_token);
        sentences[total_sentences].score = 0;
        int word_count = count_words(sentence_token);
        
        char *word_token = strtok(sentence_token, " .,?!;:");
        while (word_token != NULL) {
            sentences[total_sentences].score += word_frequency(text, word_token);
            word_token = strtok(NULL, " .,?!;:");
        }
        
        sentences[total_sentences].score /= word_count; // Average Score
        total_sentences++;
        sentence_token = strtok(NULL, ".!?");
    }

    // Sort sentences by score
    for (int i = 0; i < total_sentences - 1; i++) {
        for (int j = i + 1; j < total_sentences; j++) {
            if (sentences[i].score < sentences[j].score) {
                Sentence temp = sentences[i];
                sentences[i] = sentences[j];
                sentences[j] = temp;
            }
        }
    }

    // Create summary
    summary[0] = '\0'; // Initialize summary as empty
    int num_sentences_to_include = total_sentences > 5 ? 5 : total_sentences; // Pick top 5
    for (int i = 0; i < num_sentences_to_include; i++) {
        strcat(summary, sentences[i].sentence);
        strcat(summary, ". "); // Add period to each sentence
    }

    free(text_copy);
}

int main() {
    char text[MAX_TEXT_SIZE];
    char summary[MAX_SUMMARY_SIZE];

    printf("Enter text to summarize (max %d characters):\n", MAX_TEXT_SIZE - 1);
    if (fgets(text, MAX_TEXT_SIZE, stdin) == NULL) {
        fprintf(stderr, "Error reading text.\n");
        return EXIT_FAILURE;
    }

    text[strcspn(text, "\n")] = 0; // Strip newline

    to_lowercase(text); // Normalize case
    summarize_text(text, summary);

    printf("\nSummary:\n%s\n", summary);
    return EXIT_SUCCESS;
}