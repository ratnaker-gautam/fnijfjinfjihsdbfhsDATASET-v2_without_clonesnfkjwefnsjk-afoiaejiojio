//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define WPM_MIN 15
#define WPM_MAX 100

int main() {
    int score, wpm;
    char word[100];
    int len, i;
    int total_chars, total_words;
    time_t start, end;
    double elapsed;
    int correct_words = 0;

    printf("Welcome to the C Typing Speed Test!\n");
    printf("This test will measure your typing speed in words per minute (WPM).\n");
    printf("You will be given a random word to type, and you must type it correctly and press enter.\n");
    printf("You will have one minute to type as many words as possible.\n");
    printf("Your score will be calculated based on your accuracy and speed.\n\n");

    srand(time(NULL));
    total_chars = 0;
    total_words = 0;
    while (total_chars < 200) {
        len = rand() % 10 + 5;
        for (i = 0; i < len; ++i) {
            word[i] = rand() % 26 + 'a';
        }
        word[len] = '\0';
        total_chars += len;
        ++total_words;
    }
    printf("You will be typing %d words with a total of %d characters.\n", total_words, total_chars);
    printf("Press any key to start the test...\n");
    getchar();

    start = time(NULL);
    for (i = 0; i < total_words; ++i) {
        printf("%s", word[i]);
        fflush(stdout);
        scanf("%s", word[i]);
        correct_words += (strcmp(word[i], "") == 0);
    }
    end = time(NULL);
    elapsed = difftime(end, start);

    if (total_words == 0) {
        wpm = 0;
    } else {
        wpm = (int)(((double)correct_words / total_words) * 60.0 / elapsed + 0.5);
        if (wpm < WPM_MIN) {
            wpm = WPM_MIN;
        } else if (wpm > WPM_MAX) {
            wpm = WPM_MAX;
        }
    }

    printf("\nTest complete! Your typing speed is %d words per minute.\n", wpm);

    return 0;
}