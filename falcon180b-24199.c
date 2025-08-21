//Falcon-180B DATASET v1.0 Category: Educational ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

// Function to generate a random sentence
void generate_sentence(char* sentence) {
    char words[MAX_WORD_LENGTH];
    int sentence_length = rand() % MAX_SENTENCE_LENGTH + 1;
    int i;

    // Add random words to the sentence
    for (i = 0; i < sentence_length; i++) {
        strcpy(words, "");
        int word_length = rand() % MAX_WORD_LENGTH + 1;
        int j;
        for (j = 0; j < word_length; j++) {
            words[j] = rand() % 26 + 'a';
        }
        words[word_length] = '\0';
        strcat(sentence, words);
        strcat(sentence, " ");
    }

    // Remove the last space from the sentence
    sentence[strcspn(sentence, " ")] = '\0';
}

// Function to check if a word is a palindrome
int is_palindrome(char* word) {
    int length = strlen(word);
    int i;
    for (i = 0; i < length / 2; i++) {
        if (word[i]!= word[length - i - 1]) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a sentence is a palindrome
int is_palindrome_sentence(char* sentence) {
    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        if (!is_palindrome(token)) {
            return 0;
        }
        token = strtok(NULL, " ");
    }
    return 1;
}

int main() {
    srand(time(NULL));

    char sentence[MAX_SENTENCE_LENGTH];
    generate_sentence(sentence);

    if (is_palindrome_sentence(sentence)) {
        printf("The sentence is a palindrome.\n");
    } else {
        printf("The sentence is not a palindrome.\n");
    }

    return 0;
}