//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

struct word words[MAX_WORDS];

int main() {
    int num_words, i, j, max_length = 0;
    char input_line[1000];
    char word[MAX_WORD_LENGTH];
    time_t start_time, end_time;

    printf("Welcome to the Typing Speed Test!\n");
    printf("This program will test your typing speed.\n");
    printf("Type the words as they appear on the screen.\n");
    printf("Press enter after each word.\n");
    printf("Your score will be calculated based on your speed and accuracy.\n");
    printf("Good luck!\n\n");

    srand(time(NULL)); // initialize random seed

    // generate random words
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].length = rand() % 10 + 1; // generate random length between 1 and 10
        for (j = 0; j < words[i].length; j++) {
            words[i].word[j] = rand() % 26 + 'a'; // generate random letter from a to z
        }
        words[i].word[words[i].length] = '\0'; // add null terminator
    }

    num_words = rand() % MAX_WORDS + 1; // generate random number of words between 1 and 100

    printf("You will be typing %d words.\n", num_words);

    for (i = 0; i < num_words; i++) {
        printf("Word %d: %s\n", i + 1, words[i].word);
        fgets(input_line, 1000, stdin); // read input line
        input_line[strcspn(input_line, "\n")] = '\0'; // remove newline character
        if (strcmp(input_line, words[i].word) == 0) {
            printf("Correct!\n");
        } else {
            printf("Incorrect.\n");
        }
    }

    end_time = time(NULL);
    printf("Your score is: %d words per minute.\n", num_words / (end_time - start_time));

    return 0;
}