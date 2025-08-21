//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 10

// Function to generate a random word
void generate_word(char *word) {
    int i;
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        word[i] = 'a' + rand() % 26;
    }
    word[MAX_WORD_LENGTH] = '\0';
}

// Function to compare two strings
int compare_strings(const char *str1, const char *str2) {
    int i;
    for (i = 0; str1[i]!= '\0' && str2[i]!= '\0'; i++) {
        if (str1[i]!= str2[i]) {
            return 0;
        }
    }
    return 1;
}

// Function to print the results
void print_results(int correct_words, int total_words, float accuracy) {
    printf("Results:\n");
    printf("Correct words: %d\n", correct_words);
    printf("Total words: %d\n", total_words);
    printf("Accuracy: %.2f%%\n", accuracy * 100);
}

int main() {
    srand(time(NULL));
    char words[MAX_WORDS][MAX_WORD_LENGTH + 1];
    int num_words = 0;
    int i;

    // Generate random words
    for (i = 0; i < MAX_WORDS; i++) {
        generate_word(words[i]);
        num_words++;
    }

    // Prompt the user to enter the words
    printf("Enter the words:\n");
    for (i = 0; i < num_words; i++) {
        scanf("%s", words[i]);
    }

    // Test the user's typing speed
    int correct_words = 0;
    int total_words = 0;
    float accuracy = 0.0;
    char input[MAX_WORD_LENGTH + 1];
    int input_length = 0;
    int j;
    for (j = 0; j < num_words; j++) {
        printf("Word %d: ", j + 1);
        scanf("%s", input);
        input_length = strlen(input);
        if (input_length == strlen(words[j])) {
            if (compare_strings(input, words[j])) {
                correct_words++;
            }
            total_words++;
        }
    }
    accuracy = (float) correct_words / total_words;

    // Print the results
    print_results(correct_words, total_words, accuracy);

    return 0;
}