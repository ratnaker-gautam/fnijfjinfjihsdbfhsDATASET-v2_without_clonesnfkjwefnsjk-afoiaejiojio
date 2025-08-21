//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MIN_WORD_LEN 3

// Function to check if a string is a valid word
int is_word(char *str) {
    int len = strlen(str);
    if (len < MIN_WORD_LEN) {
        return 0;
    }
    for (int i = 0; i < len; i++) {
        if (!isalnum(str[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to load words from a file
int load_words(char *filename, char **words) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return 0;
    }
    char line[256];
    int count = 0;
    while (fgets(line, 256, fp)!= NULL) {
        char *word = strtok(line, " \t\n");
        while (word!= NULL) {
            if (count >= MAX_WORDS) {
                break;
            }
            if (is_word(word)) {
                words[count++] = strdup(word);
            }
            word = strtok(NULL, " \t\n");
        }
    }
    fclose(fp);
    return count;
}

// Function to check if a message is spam
int is_spam(char *message, char **words, int num_words) {
    int spam_score = 0;
    int num_spam_words = 0;
    for (int i = 0; i < num_words; i++) {
        if (strstr(message, words[i])!= NULL) {
            spam_score += 10;
            num_spam_words++;
        }
    }
    if (num_spam_words > 0) {
        spam_score -= num_spam_words * 5;
    }
    if (spam_score >= 50) {
        return 1;
    } else {
        return 0;
    }
}

// Main function
int main() {
    char *words[MAX_WORDS];
    int num_words = load_words("words.txt", words);
    char message[1024];
    printf("Enter message: ");
    fgets(message, 1024, stdin);
    int is_spam_message = is_spam(message, words, num_words);
    if (is_spam_message) {
        printf("Message is spam.\n");
    } else {
        printf("Message is not spam.\n");
    }
    return 0;
}