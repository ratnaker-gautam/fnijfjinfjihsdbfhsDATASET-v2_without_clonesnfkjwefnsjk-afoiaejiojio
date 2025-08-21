//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000
#define MIN_WORD_LEN 3

// Function to count the frequency of each word in the input text
void count_words(char *text, int *word_count) {
    char word[MAX_WORD_LEN], *p;
    int i = 0;

    while (*text) {
        if (isalpha(*text)) {
            p = text;
            while (isalpha(*p)) {
                p++;
            }
            strncpy(word, text, p - text);
            word[p - text] = '\0';

            if (strlen(word) >= MIN_WORD_LEN) {
                word_count[i]++;
            }
            i++;
        }
        text++;
    }
}

// Function to check if the input text is spam or not
int check_spam(int *word_count, int num_words) {
    int i, spam_score = 0;

    for (i = 0; i < num_words; i++) {
        if (word_count[i] > 1) {
            spam_score += (word_count[i] - 1) * 10;
        }
    }

    return spam_score;
}

// Main function to read the input text, count the frequency of each word, and check if it is spam or not
int main() {
    char input_text[MAX_LINE_LEN];
    int word_count[26] = {0}; // Assuming only 26 words in the English language
    int num_words = 0;
    int spam_score;

    printf("Enter the input text: ");
    fgets(input_text, MAX_LINE_LEN, stdin);

    count_words(input_text, word_count);
    num_words = sizeof(word_count) / sizeof(word_count[0]);

    spam_score = check_spam(word_count, num_words);

    if (spam_score > 0) {
        printf("Input text is spam with a score of %d\n", spam_score);
    } else {
        printf("Input text is not spam\n");
    }

    return 0;
}