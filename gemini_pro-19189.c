//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: Claude Shannon
// Entropy-based Typing Speed Test

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TEXT_LEN 1000
#define ALPHABET_SIZE 26

// Entropy function
double entropy(char *text) {
    int char_freq[ALPHABET_SIZE] = {0};
    int text_len = strlen(text);

    // Calculate character frequencies
    for (int i = 0; i < text_len; i++) {
        int char_index = text[i] - 'a';
        char_freq[char_index]++;
    }

    // Calculate entropy
    double entropy = 0;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        double prob = (double)char_freq[i] / text_len;
        if (prob > 0) {
            entropy += prob * log2(prob);
        }
    }
    return entropy;
}

// Main function
int main() {
    // Generate random text
    srand(time(0));
    char text[TEXT_LEN];
    for (int i = 0; i < TEXT_LEN; i++) {
        text[i] = 'a' + rand() % ALPHABET_SIZE;
    }
    text[TEXT_LEN - 1] = '\0';

    // Display text
    printf("Type the following text as quickly as possible:\n\n%s\n", text);

    // Start timer
    clock_t start_time = clock();

    // Get user input
    char input[TEXT_LEN];
    scanf("%s", input);

    // Stop timer and calculate elapsed time
    clock_t end_time = clock();
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Calculate typing speed
    int num_chars = strlen(input);
    double typing_speed = num_chars / elapsed_time;

    // Calculate entropy of typed text
    double typed_entropy = entropy(input);

    // Display results
    printf("\nYour typing speed: %.2f characters per second\n", typing_speed);
    printf("Entropy of typed text: %.4f bits per character\n", typed_entropy);

    return 0;
}