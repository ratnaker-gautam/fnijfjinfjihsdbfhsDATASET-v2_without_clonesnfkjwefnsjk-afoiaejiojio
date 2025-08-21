//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: Donald Knuth
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

void reverse_string(char* str, int length) {
    char* start = str;
    char* end = str + length - 1;
    while (start < end) {
        char temp = *start;
        *start++ = *end;
        *end-- = temp;
    }
}

int is_palindrome(char* str, int length) {
    reverse_string(str, length);
    return strcmp(str, str + length - 1) == 0;
}

int is_sentence_palindrome(char* sentence) {
    int length = strlen(sentence);
    if (length <= 1) {
        return 1;
    }

    char* words[MAX_WORD_LENGTH];
    int num_words = 0;
    char* curr_word = strtok(sentence, " ");
    while (curr_word!= NULL && num_words < MAX_WORD_LENGTH) {
        words[num_words++] = curr_word;
        curr_word = strtok(NULL, " ");
    }

    int i = 0;
    while (i < num_words) {
        int j = num_words - 1 - i;
        if (!is_palindrome(words[i], strlen(words[i]))) {
            return 0;
        }
        i++;
    }

    return 1;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    if (is_sentence_palindrome(sentence)) {
        printf("The sentence is a palindrome.\n");
    } else {
        printf("The sentence is not a palindrome.\n");
    }

    return 0;
}