//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_WORDS 100
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN + 1];
    int len;
} Word;

// Generate a random word
Word generate_word() {
    Word word;
    int len = rand() % MAX_WORD_LEN + 1;
    for (int i = 0; i < len; i++) {
        word.word[i] = 'a' + rand() % 26;
    }
    word.word[len] = '\0';
    word.len = len;
    return word;
}

// Get a word from the user
Word get_word_from_user() {
    Word word;
    printf("Type a word: ");
    scanf("%s", word.word);
    word.len = strlen(word.word);
    return word;
}

// Compare two words
int compare_words(Word word1, Word word2) {
    if (word1.len != word2.len) {
        return word1.len - word2.len;
    }
    for (int i = 0; i < word1.len; i++) {
        if (word1.word[i] != word2.word[i]) {
            return word1.word[i] - word2.word[i];
        }
    }
    return 0;
}

// Test the user's typing speed
void test_typing_speed() {
    // Generate a list of random words
    Word words[NUM_WORDS];
    for (int i = 0; i < NUM_WORDS; i++) {
        words[i] = generate_word();
    }

    // Start the timer
    clock_t start_time = clock();

    // Get the words from the user
    for (int i = 0; i < NUM_WORDS; i++) {
        Word user_word = get_word_from_user();

        // Compare the user's word to the correct word
        int result = compare_words(user_word, words[i]);
        if (result != 0) {
            printf("Incorrect word! The correct word is: %s\n", words[i].word);
        }
    }

    // Stop the timer
    clock_t end_time = clock();

    // Calculate the typing speed
    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    double typing_speed = NUM_WORDS / time_taken;

    // Print the typing speed
    printf("Your typing speed is: %.2f words per minute\n", typing_speed);
}

int main() {
    srand(time(NULL));
    test_typing_speed();
    return 0;
}