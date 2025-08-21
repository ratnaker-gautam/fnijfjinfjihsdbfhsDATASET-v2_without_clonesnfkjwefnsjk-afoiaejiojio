//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 50
#define MAX_CHAR_PER_WORD 15

char romantic_text[MAX_WORDS][MAX_CHAR_PER_WORD] = {
    "love", "whisper", "moonlight", "heartfelt",
    "passion", "eternal", "dream", "embrace",
    "kiss", "serendipity", "blossom", "infinite",
    "tender", "beloved", "sweetheart", "journey",
    "devotion", "desire", "affection", "cherish",
    "promise", "soulmate", "radiant", "together",
    "harmony", "blissful", "adore", "wonder",
    "blooming", "caress", "sparkle", "forever",
    "gentle", "moonbeam", "starlight", "enchantment",
    "delight", "pillowtalk", "intimacy", "connection",
    "affinity", "fascination", "tantalizing", "joy",
    "whimsy", "euphoria", "heartbeat", "destiny",
    "fairytale", "kindred", "romance", "everlasting",
    "yearning", "luminous", "hope", "tranquility"
};

void display_intro() {
    printf("************************************\n");
    printf("* Welcome to the Romantic Typing Test! *\n");
    printf("************************************\n\n");
    printf("Let your fingers dance across the keyboard\n");
    printf("as we explore words of love and tenderness.\n\n");
    printf("You'll be tested on your speed and accuracy.\n");
    printf("May the rhythm of your typing mirror the beat of your heart!\n\n");
}

void display_instructions() {
    printf("Instructions:\n");
    printf("1. Type the romantic words as they appear.\n");
    printf("2. Press Enter after typing each word.\n");
    printf("3. Your time will be measured, and your performance will be revealed.\n");
    printf("4. Let's create a symphony of words together!\n\n");
}

void generate_random_words(char result[][MAX_CHAR_PER_WORD], int count) {
    srand(time(0));
    for (int i = 0; i < count; i++) {
        int index = rand() % MAX_WORDS;
        strcpy(result[i], romantic_text[index]);
    }
}

void start_typing_test() {
    char typed_word[MAX_CHAR_PER_WORD];
    char words_to_type[MAX_WORDS][MAX_CHAR_PER_WORD];
    int word_count = 10; // Number of words to type
    int correct_count = 0;

    generate_random_words(words_to_type, word_count);

    printf("Ready? Set. Go!\n\n");

    clock_t start_time = clock();

    for (int i = 0; i < word_count; i++) {
        printf("Type the word: %s\n", words_to_type[i]);
        scanf("%s", typed_word);

        // Convert both to lowercase for case insensitive matching
        for (int j = 0; j < strlen(typed_word); j++) {
            typed_word[j] = tolower(typed_word[j]);
        }
        for (int j = 0; j < strlen(words_to_type[i]); j++) {
            words_to_type[i][j] = tolower(words_to_type[i][j]);
        }

        if (strcmp(typed_word, words_to_type[i]) == 0) {
            correct_count++;
            printf("Correct! %s...\n", typed_word);
        } else {
            printf("Oops! You typed: %s instead of %s...\n", typed_word, words_to_type[i]);
        }
    }

    clock_t end_time = clock();
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    printf("\nTest complete!\n");
    printf("Total words: %d\n", word_count);
    printf("Correct words: %d\n", correct_count);
    printf("Time taken: %.2f seconds\n", time_taken);
    printf("Your typing speed: %.2f words per minute\n", (correct_count / time_taken) * 60.0);
}

int main() {
    display_intro();
    display_instructions();
    start_typing_test();
    return 0;
}