//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: happy
// Happy Spam Detection System in C
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

// Define a structure to represent a word
typedef struct {
    char* word;
    int frequency;
} Word;

// Define a function to count the frequency of a word in a message
int count_frequency(char* message, char* word) {
    int count = 0;
    char* ptr = message;
    while ((ptr = strstr(ptr, word)) != NULL) {
        count++;
        ptr += strlen(word);
    }
    return count;
}

// Define a function to calculate the spam score of a message
int calculate_spam_score(char* message) {
    int spam_score = 0;
    char* words[] = {"viagra", "pills", "pharmacy", "sale", "discount"};
    for (int i = 0; i < sizeof(words) / sizeof(char*); i++) {
        int frequency = count_frequency(message, words[i]);
        spam_score += frequency * frequency;
    }
    return spam_score;
}

// Define a function to classify a message as spam or not spam
bool is_spam(char* message) {
    int spam_score = calculate_spam_score(message);
    if (spam_score > 10) {
        return true;
    } else {
        return false;
    }
}

// Test the spam detection system
int main() {
    char* message1 = "This is a test message";
    char* message2 = "Buy viagra online";
    char* message3 = "Buy cheap pills";
    char* message4 = "Order discount pills";
    char* message5 = "Buy pharmacy sale";

    if (is_spam(message1)) {
        printf("Message 1 is spam\n");
    } else {
        printf("Message 1 is not spam\n");
    }

    if (is_spam(message2)) {
        printf("Message 2 is spam\n");
    } else {
        printf("Message 2 is not spam\n");
    }

    if (is_spam(message3)) {
        printf("Message 3 is spam\n");
    } else {
        printf("Message 3 is not spam\n");
    }

    if (is_spam(message4)) {
        printf("Message 4 is spam\n");
    } else {
        printf("Message 4 is not spam\n");
    }

    if (is_spam(message5)) {
        printf("Message 5 is spam\n");
    } else {
        printf("Message 5 is not spam\n");
    }

    return 0;
}