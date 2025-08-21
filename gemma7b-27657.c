//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: single-threaded
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 10

char words[MAX_WORDS][20] = {
    "The quick brown fox jumps over the lazy dog.",
    "A wise old owl sits on a tree.",
    "A merry band of travelers went on a journey.",
    "The early bird gets the worm.",
    "The cat sat on the mat.",
    "A spider spun a web.",
    "The clock ticked loudly.",
    "The clock struck twelve.",
    "The wind blew wildly.",
    "The flowers bloomed."
};

int main() {
    char text[200];
    int i, words_read = 0, time_start, time_end;
    float speed;

    printf("Please read the following text and type it as quickly as possible:\n\n");

    for (i = 0; i < MAX_WORDS; i++) {
        printf("%s\n", words[i]);
    }

    printf("\nPlease start typing now...\n");

    time_start = clock();

    fgets(text, 200, stdin);

    time_end = clock();

    words_read = words_read + count_words(text);

    speed = (words_read * 60) / (time_end - time_start);

    printf("\nYour typing speed is: %.2f words per minute.", speed);

    return 0;
}

int count_words(char *text) {
    int words_count = 0;
    char *word = strtok(text, " ");

    while (word) {
        words_count++;
        word = strtok(NULL, " ");
    }

    return words_count;
}