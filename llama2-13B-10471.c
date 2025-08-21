//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 100

int main() {
    char str[MAX_LENGTH];
    int i, j, k;
    int word_count = 0;
    int letter_count[26] = {0};

    // Generate a random sentence
    srand(time(NULL));
    for (i = 0; i < MAX_LENGTH; i++) {
        str[i] = 'a' + (rand() % 26);
    }

    // Count the number of words and letters
    for (i = 0; i < MAX_LENGTH; i++) {
        if (str[i] == ' ' || str[i] == '\n') {
            word_count++;
            letter_count[str[i] - 'a']++;
        }
    }

    // Print the results
    printf("The sentence has %d words and %d letters.\n", word_count, letter_count['e']);

    // Reverse the sentence
    for (i = 0, j = MAX_LENGTH - 1; i < MAX_LENGTH; i++, j--) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }

    // Print the reversed sentence
    printf("The sentence in reverse order is: %s\n", str);

    // Replace all vowels with asterisks
    for (i = 0; i < MAX_LENGTH; i++) {
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u') {
            str[i] = '*';
        }
    }

    // Print the sentence with replaced vowels
    printf("The sentence with replaced vowels is: %s\n", str);

    // Find the longest word in the sentence
    int longest_word_length = 0;
    char longest_word[20];
    for (i = 0; i < MAX_LENGTH; i++) {
        if (str[i] != ' ' && str[i] != '\n') {
            int word_length = 0;
            for (j = i + 1; j < MAX_LENGTH; j++) {
                if (str[j] == ' ' || str[j] == '\n') break;
                word_length++;
            }
            if (word_length > longest_word_length) {
                longest_word_length = word_length;
                strcpy(longest_word, &str[i]);
            }
        }
    }

    // Print the longest word
    printf("The longest word in the sentence is: %s\n", longest_word);

    return 0;
}