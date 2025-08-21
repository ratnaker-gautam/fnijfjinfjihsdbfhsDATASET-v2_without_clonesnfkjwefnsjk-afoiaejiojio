//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 1000
#define MIN_WORD_LENGTH 3
#define MIN_WORD_FREQUENCY 2

// Function to remove punctuation from a string
void remove_punctuation(char* str) {
    int i, j;
    for (i = 0, j = 0; str[i]!= '\0'; i++) {
        if (!isspace(str[i]) &&!ispunct(str[i])) {
            str[j++] = tolower(str[i]);
        }
    }
    str[j] = '\0';
}

// Function to split a string into words
void split_string(char* str, char* words[]) {
    int i = 0;
    char* word;
    word = strtok(str, " ");
    while (word!= NULL) {
        if (strlen(word) >= MIN_WORD_LENGTH) {
            words[i++] = word;
        }
        word = strtok(NULL, " ");
    }
}

// Function to count the frequency of each word
void count_words(char* words[], int num_words, int word_frequency[]) {
    int i;
    for (i = 0; i < num_words; i++) {
        word_frequency[i] = 0;
    }
    char* word;
    while ((word = strtok(NULL, " "))!= NULL) {
        int j;
        for (j = 0; j < num_words; j++) {
            if (strcmp(word, words[j]) == 0) {
                word_frequency[j]++;
                break;
            }
        }
    }
}

// Function to classify the email as spam or not
int classify_email(int num_words, int word_frequency[]) {
    int i;
    int spam_count = 0;
    for (i = 0; i < num_words; i++) {
        if (word_frequency[i] >= MIN_WORD_FREQUENCY) {
            spam_count++;
        }
    }
    if (spam_count >= 3) {
        return 1; // Spam
    } else {
        return 0; // Not spam
    }
}

int main() {
    char email[1000];
    char* words[MAX_NUM_WORDS];
    int num_words = 0;
    int word_frequency[MAX_NUM_WORDS] = {0};
    char* token;
    int i;
    printf("Enter an email:\n");
    fgets(email, sizeof(email), stdin);
    remove_punctuation(email);
    split_string(email, words);
    count_words(words, num_words, word_frequency);
    int is_spam = classify_email(num_words, word_frequency);
    if (is_spam) {
        printf("Email is spam!\n");
    } else {
        printf("Email is not spam.\n");
    }
    return 0;
}