//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Initialize our spam-fighting arsenal!
#define SPAM_THRESHOLD 0.8
#define MAX_WORDS 500
#define MAX_WORD_LEN 50
#define NUM_STOPWORDS 100

// Declare our spam-busting variables!
int word_count;
char* words[MAX_WORDS];
int word_freq[MAX_WORDS];
char* stopwords[NUM_STOPWORDS];
double spam_score;

// Prepare our valiant stopwords to wage war on spam!
void init_stopwords() {
    stopwords[0] = "a";
    stopwords[1] = "an";
    stopwords[2] = "the";
    stopwords[3] = "and";
    stopwords[4] = "but";
    stopwords[5] = "or";
    stopwords[6] = "nor";
    stopwords[7] = "yet";
    stopwords[8] = "so";
    stopwords[9] = "for";
    // Keep adding your stopwords here!
}

// Identify the text's unique words and count their appearances!
void analyze_text(char* text) {
    // Reset our counting variables!
    word_count = 0;
    memset(words, 0, sizeof(words));
    memset(word_freq, 0, sizeof(word_freq));
    
    // Break the text into individual words!
    char* word = strtok(text, " ,.-;!?");
    while (word != NULL) {
        // Convert the word to lowercase for fairness!
        for (int i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }
        
        // Skip stopwords, because they're not worth our time!
        int is_stopword = 0;
        for (int i = 0; i < NUM_STOPWORDS; i++) {
            if (strcmp(word, stopwords[i]) == 0) {
                is_stopword = 1;
                break;
            }
        }
        if (is_stopword) {
            word = strtok(NULL, " ,.-;!?");
            continue;
        }
        
        // Check if the word is already in our list!
        int found = 0;
        for (int i = 0; i < word_count; i++) {
            if (strcmp(word, words[i]) == 0) {
                word_freq[i]++;
                found = 1;
                break;
            }
        }
        
        // If not, add it to our list!
        if (!found) {
            words[word_count] = strdup(word);
            word_freq[word_count] = 1;
            word_count++;
        }
        
        // Grab the next word!
        word = strtok(NULL, " ,.-;!?");
    }
}

// Calculate the spamminess score of the text!
void calculate_spam_score() {
    spam_score = 0.0;
    for (int i = 0; i < word_count; i++) {
        // Increase spam score if the word is common in spam emails!
        if (word_freq[i] > 5) {
            spam_score += 0.1;
        }
        
        // Decrease spam score if the word is unlikely to appear in spam!
        if (word_freq[i] < 3) {
            spam_score -= 0.05;
        }
    }
}

// Announce our verdict with dramatic flair!
void deliver_verdict() {
    if (spam_score >= SPAM_THRESHOLD) {
        printf("**SPAM ALERT!!** This text is as spammy as a can of unwanted corned beef!\n");
    } else {
        printf("**HAM DELIVERED!** This text is as legitimate as a freshly baked pie.\n");
    }
}

// Orchestrate our spam-fighting symphony!
int main() {
    init_stopwords();
    
    // Get the text to be analyzed!
    char text[1000];
    printf("Copy-paste the text you want to check below:\n");
    fgets(text, 1000, stdin);
    
    // Analyze the text and calculate its spamminess!
    analyze_text(text);
    calculate_spam_score();
    
    // Deliver our verdict with the utmost confidence!
    deliver_verdict();
    
    return 0;
}