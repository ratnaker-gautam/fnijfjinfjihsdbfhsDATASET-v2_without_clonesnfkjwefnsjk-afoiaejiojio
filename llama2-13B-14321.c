//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT_LEN 1024
#define MAX_STR_LEN 256

// Function to print a happy face
void print_happy(void) {
    printf(":) ");
}

// Function to print a sad face
void print_sad(void) {
    printf(":( ");
}

// Function to get a random number between 1 and 10
int get_random_number(void) {
    return (rand() % 10) + 1;
}

// Function to get a random word from a list of words
char *get_random_word(char *words[], int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (i == get_random_number()) {
            return words[i];
        }
    }
    return NULL;
}

int main(void) {
    // Define a list of words
    char words[] = "hello world how are you today?";
    char *words_array[10] = {
        "hello",
        "world",
        "how",
        "are",
        "you",
        "today",
        NULL
    };

    // Print a happy face
    print_happy();

    // Get a random number between 1 and 10
    int num = get_random_number();

    // Get a random word from the list
    char *word = get_random_word(words_array, 10);

    // Print the random word
    printf("%s\n", word);

    // Print a sad face
    print_sad();

    return 0;
}