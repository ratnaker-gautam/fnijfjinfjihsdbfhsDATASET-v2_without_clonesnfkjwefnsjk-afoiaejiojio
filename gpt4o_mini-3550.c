//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 300
#define MAX_SENTENCES 100

// Structure to hold sentences and their scores
typedef struct {
    char sentence[256];
    int score;
} Sentence;

// Function prototypes
void extract_sentences(char *text, char sentences[MAX_SENTENCES][256], int *sentence_count);
int calculate_sentence_score(const char *sentence, const char *keywords[], int keyword_count);
void summarize_text(char *text, char *summary);

int main() {
    // Prepare to be shocked! Behold, the text awaits!
    char text[MAX_TEXT_LENGTH] = 
        "In a world where technology and nature collide, challenges arise. "
        "Everyone thought they were prepared for the inevitable storms. "
        "But nobody expected the complete blackout! "
        "Chaos ensued, with people scrambling for answers, "
        "each heartbeat resonating louder than thunder. "
        "Could humanity survive this unprecedented darkness? "
        "Or was it just the calm before every storm? "
        "The government declared a state of emergency. "
        "But questions were spiraling like meteors: What will happen next? "
        "Can we find the way back to light again? "
        "You won't believe what comes next! ";

    char summary[MAX_SUMMARY_LENGTH];
    
    // Summarizing the shocking text
    summarize_text(text, summary);

    // Surprise! The summary is here!
    printf("Summary:\n%s\n", summary);
    
    return 0;
}

// This function extracts sentences from the text
void extract_sentences(char *text, char sentences[MAX_SENTENCES][256], int *sentence_count) {
    char *token;
    char *delimiters = ".!?";
    int count = 0;

    token = strtok(text, delimiters);
    while (token != NULL && count < MAX_SENTENCES) {
        strncpy(sentences[count], token, 255);
        sentences[count][255] = '\0'; // Ensure null-termination
        count++;
        token = strtok(NULL, delimiters);
    }
    *sentence_count = count;
}

// This function scores sentences based on the presence of keywords
int calculate_sentence_score(const char *sentence, const char *keywords[], int keyword_count) {
    int score = 0;
    for (int i = 0; i < keyword_count; i++) {
        if (strstr(sentence, keywords[i]) != NULL) {
            score++;
        }
    }
    return score;
}

// This function summarizes the given text
void summarize_text(char *text, char *summary) {
    char sentences[MAX_SENTENCES][256];
    int sentence_count;
    
    // Keywords that will make us gasp with excitement
    const char *keywords[] = {"storm", "chaos", "darkness", "survive", "light", "government", "emergency"};
    int keyword_count = sizeof(keywords) / sizeof(keywords[0]);

    // Extract sentences from the text
    extract_sentences(text, sentences, &sentence_count);

    Sentence scored_sentences[MAX_SENTENCES];
    int scored_count = 0;

    // Scores each sentence based on keywords
    for (int i = 0; i < sentence_count; i++) {
        scored_sentences[i].score = calculate_sentence_score(sentences[i], keywords, keyword_count);
        strcpy(scored_sentences[i].sentence, sentences[i]);
        // Debugging output: shocked to see the scores
        printf("Shock! Sentence: '%s' Score: %d\n", scored_sentences[i].sentence, scored_sentences[i].score);
        scored_count++;
    }

    // Sort sentences based on scores (simple bubble sort for educational shock)
    for (int i = 0; i < scored_count - 1; i++) {
        for (int j = 0; j < scored_count - i - 1; j++) {
            if (scored_sentences[j].score < scored_sentences[j + 1].score) {
                // Swap
                Sentence temp = scored_sentences[j];
                scored_sentences[j] = scored_sentences[j + 1];
                scored_sentences[j + 1] = temp;
            }
        }
    }

    // Prepare the summary from top scored sentences
    summary[0] = '\0'; // Start with an empty summary
    for (int i = 0; i < scored_count && i < 3; i++) { // Taking top 3 sentences
        strcat(summary, scored_sentences[i].sentence);
        strcat(summary, ". "); // Adding a period to separate sentences
    }
    
    // Final shock: the summary is complete!
    printf("Summary completed! Be amazed by the brevity and impact!\n");
}