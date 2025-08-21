//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WORD_LENGTH 5 // length of the random word
#define NUM_WORDS 10 // number of words to type
#define TIME_LIMIT 60 // time limit in seconds

void generate_word(char *word) {
    const char *vowels = "aeiouAEIOU";
    const char *consonants = "bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ";
    const char *numbers = "0123456789";

    char vowel = vowels[rand() % strlen(vowels)];
    char consonant = consonants[rand() % strlen(consonants)];
    char number = numbers[rand() % strlen(numbers)];

    word[0] = vowel;
    word[1] = consonant;
    word[2] = number;
    word[3] = consonant;
    word[4] = '\0';
}

int main() {
    srand(time(NULL));

    char words[NUM_WORDS][WORD_LENGTH + 1]; // array to store random words
    int i;
    for (i = 0; i < NUM_WORDS; i++) {
        generate_word(words[i]);
    }

    printf("You have %d seconds to type the following %d words:\n", TIME_LIMIT, NUM_WORDS);

    for (i = 0; i < NUM_WORDS; i++) {
        printf("%s ", words[i]);
    }

    int num_correct = 0;
    int num_incorrect = 0;
    int num_missed = 0;

    time_t start_time = time(NULL);
    time_t end_time;

    while (difftime(end_time, start_time) < TIME_LIMIT) {
        char input[WORD_LENGTH + 1];
        scanf("%s", input);

        int j;
        for (j = 0; j < NUM_WORDS; j++) {
            if (strcmp(input, words[j]) == 0) {
                num_correct++;
                break;
            }
        }

        if (j == NUM_WORDS) {
            num_incorrect++;
        }
    }

    num_missed = NUM_WORDS - num_correct - num_incorrect;

    printf("\nResults:\n");
    printf("Correct: %d\n", num_correct);
    printf("Incorrect: %d\n", num_incorrect);
    printf("Missed: %d\n", num_missed);

    return 0;
}