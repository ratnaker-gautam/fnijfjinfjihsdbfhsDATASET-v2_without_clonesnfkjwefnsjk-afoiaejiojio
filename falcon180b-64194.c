//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_LENGTH 100
#define WPM_INTERVAL 5 // Words per minute interval

char* words[] = {"apple", "banana", "cherry", "date", "elderberry", "fig", "grape", "honeydew", "kiwi", "lemon", "mango", "nectarine", "orange", "peach", "plum", "quince", "raspberry", "strawberry", "tangerine", "watermelon"};

int main() {
    int length = 0;
    int correct = 0;
    int incorrect = 0;
    int total_words = 0;
    int wpm = 0;
    int start_time, end_time;
    char input[MAX_LENGTH];
    char* word;

    srand(time(NULL));
    length = rand() % 5 + 5; // Random length between 5 and 10

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be typing %d random words.\n", length);
    printf("Press enter to begin...\n");
    getchar();

    start_time = clock();
    for (int i = 0; i < length; i++) {
        word = words[rand() % 20]; // Random word from array
        strcpy(input, word);
        input[strlen(word)] = '\0'; // Add null terminator

        printf("%s\n", input);
        fflush(stdout);

        int j = 0;
        while (j < strlen(word) && isalpha(input[j])) {
            if (tolower(input[j])!= tolower(word[j])) {
                incorrect++;
            } else {
                correct++;
            }
            j++;
        }

        total_words++;
    }

    end_time = clock();
    wpm = (total_words * 60) / (end_time - start_time);

    printf("\nTest complete!\n");
    printf("You typed %d words correctly and %d words incorrectly.\n", correct, incorrect);
    printf("Your typing speed is %d words per minute.\n", wpm);

    return 0;
}