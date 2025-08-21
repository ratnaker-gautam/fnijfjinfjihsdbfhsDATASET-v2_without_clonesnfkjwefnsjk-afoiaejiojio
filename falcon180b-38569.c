//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WPM 200
#define MIN_WPM 20
#define MIN_WORDS 10
#define MAX_WORDS 100

typedef struct {
    char *word;
    int length;
} Word;

int main() {
    char *text = "The quick brown fox jumps over the lazy dog. ";
    char *words[MAX_WORDS];
    int num_words = 0;
    int word_lengths[MAX_WORDS];
    int total_chars = 0;
    int num_correct = 0;
    int num_incorrect = 0;
    int num_skipped = 0;
    int start_time = 0;
    int end_time = 0;
    int elapsed_time = 0;
    int wpm = 0;

    srand(time(NULL));
    int rand_index = rand() % strlen(text);
    char *word = strtok(text, " ");
    while (word!= NULL) {
        if (num_words >= MAX_WORDS) {
            break;
        }
        if (strlen(word) > 0) {
            words[num_words] = word;
            word_lengths[num_words] = strlen(word);
            total_chars += word_lengths[num_words];
            num_words++;
        }
        word = strtok(NULL, " ");
    }

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be typing the following text:\n%s\n", text);

    printf("Press ENTER to begin...\n");
    getchar();

    start_time = clock();

    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
        fflush(stdout);
        char input[100];
        scanf("%s", input);

        if (strcmp(input, words[i]) == 0) {
            num_correct++;
        } else if (strcmp(input, "")!= 0) {
            num_incorrect++;
        }
    }

    end_time = clock();
    elapsed_time = (end_time - start_time) / (double)CLOCKS_PER_SEC;

    wpm = (int)round(total_chars / (elapsed_time / 60.0));

    if (num_words == 0) {
        printf("You did not type any words.\n");
    } else {
        printf("You typed %d words correctly and %d words incorrectly.\n", num_correct, num_incorrect);
        printf("You skipped %d words.\n", num_skipped);
        printf("Your typing speed is %d WPM.\n", wpm);
    }

    return 0;
}