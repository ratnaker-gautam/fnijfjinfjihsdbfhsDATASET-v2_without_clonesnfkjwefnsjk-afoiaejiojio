//Code Llama-13B DATASET v1.0 Category: Sentiment analysis tool ; Style: brave
// Sentiment Analysis Tool in C
// Brave Style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1000
#define MAX_SENT 10

// Structure to store a sentence
typedef struct {
    char sentence[MAX_LEN];
    int sentiment;
} Sentence;

// Function to read a sentence from the user
void read_sentence(Sentence *s) {
    char temp[MAX_LEN];
    printf("Enter a sentence: ");
    fgets(temp, MAX_LEN, stdin);
    strcpy(s->sentence, temp);
}

// Function to calculate the sentiment of a sentence
int calculate_sentiment(Sentence *s) {
    int len = strlen(s->sentence);
    int score = 0;
    for (int i = 0; i < len; i++) {
        if (isalpha(s->sentence[i])) {
            if (s->sentence[i] == 'a' || s->sentence[i] == 'e' || s->sentence[i] == 'i' || s->sentence[i] == 'o' || s->sentence[i] == 'u') {
                score++;
            } else {
                score--;
            }
        }
    }
    return score;
}

// Function to print the sentiment of a sentence
void print_sentiment(Sentence *s) {
    printf("Sentiment: %d\n", s->sentiment);
}

// Main function
int main() {
    Sentence sentences[MAX_SENT];
    int i, j;

    // Read sentences from the user
    for (i = 0; i < MAX_SENT; i++) {
        read_sentence(&sentences[i]);
    }

    // Calculate the sentiment of each sentence
    for (i = 0; i < MAX_SENT; i++) {
        sentences[i].sentiment = calculate_sentiment(&sentences[i]);
    }

    // Print the sentiment of each sentence
    for (i = 0; i < MAX_SENT; i++) {
        print_sentiment(&sentences[i]);
    }

    return 0;
}