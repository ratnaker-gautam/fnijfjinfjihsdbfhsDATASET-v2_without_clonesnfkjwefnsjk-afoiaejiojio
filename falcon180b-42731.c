//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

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
void split_string(char* str, char words[MAX_WORDS][MAX_WORD_LENGTH]) {
    int i, j;
    char* token;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i][0] = '\0';
    }
    token = strtok(str, " ");
    while (token!= NULL) {
        remove_punctuation(token);
        strcpy(words[i], token);
        i++;
        if (i >= MAX_WORDS) {
            break;
        }
        token = strtok(NULL, " ");
    }
}

// Function to calculate the spam score of an email
int calculate_spam_score(char words[MAX_WORDS][MAX_WORD_LENGTH]) {
    int i, j;
    int spam_score = 0;
    char spam_words[20][MAX_WORD_LENGTH] = {"viagra", "cialis", "levitra", "mortgage", "loan", "refinance", "insurance", "debt", "credit", "free", "money", "earn", "work", "job", "opportunity", "discount", "cheap", "low", "rate", "offer"};
    for (i = 0; i < 20; i++) {
        for (j = 0; j < MAX_WORDS; j++) {
            if (strcmp(spam_words[i], words[j]) == 0) {
                spam_score += 5;
            }
        }
    }
    return spam_score;
}

// Function to classify an email as spam or not spam
void classify_email(int spam_score) {
    if (spam_score >= 10) {
        printf("SPAM\n");
    } else {
        printf("NOT SPAM\n");
    }
}

int main() {
    char email[1000];
    printf("Enter email: ");
    fgets(email, sizeof(email), stdin);
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    split_string(email, words);
    int spam_score = calculate_spam_score(words);
    classify_email(spam_score);
    return 0;
}