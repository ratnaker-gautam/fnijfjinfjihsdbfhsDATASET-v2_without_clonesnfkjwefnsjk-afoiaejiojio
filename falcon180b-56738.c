//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 1000
#define MAX_SENTENCE_LENGTH 10000

int is_palindrome(char* word) {
    int length = strlen(word);
    for (int i = 0; i < length/2; i++) {
        if (tolower(word[i])!= tolower(word[length-i-1])) {
            return 0;
        }
    }
    return 1;
}

int is_palindrome_sentence(char* sentence) {
    int length = strlen(sentence);
    char* words[MAX_WORD_LENGTH];
    int num_words = 0;
    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        if (num_words >= MAX_WORD_LENGTH) {
            break;
        }
        if (strlen(token) > MAX_WORD_LENGTH) {
            break;
        }
        words[num_words] = token;
        num_words++;
        token = strtok(NULL, " ");
    }
    for (int i = 0; i < num_words; i++) {
        if (!is_palindrome(words[i])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    if (is_palindrome_sentence(sentence)) {
        printf("The sentence is a palindrome.\n");
    } else {
        printf("The sentence is not a palindrome.\n");
    }
    return 0;
}