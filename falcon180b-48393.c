//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_WORDS 1000
#define MAX_TIME 60

struct word {
    char text[MAX_WORD_LENGTH + 1];
    int length;
};

struct word words[MAX_WORDS];
int num_words = 0;

void load_words() {
    FILE *file = fopen("words.txt", "r");
    if (!file) {
        printf("Error: Could not open words.txt\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH + 1];
    while (fgets(line, MAX_WORD_LENGTH, file)) {
        int length = strlen(line);
        if (length > 0 && length <= MAX_WORD_LENGTH) {
            strcpy(words[num_words].text, line);
            words[num_words].length = length;
            num_words++;
        }
    }

    fclose(file);
}

void shuffle_words() {
    for (int i = 0; i < num_words; i++) {
        int rand_index = rand() % num_words;
        struct word temp = words[i];
        words[i] = words[rand_index];
        words[rand_index] = temp;
    }
}

int main() {
    srand(time(NULL));

    load_words();
    shuffle_words();

    int score = 0;
    int missed_words = 0;

    printf("Welcome to the Cheerful Typing Speed Test!\n\n");
    printf("You will have %d seconds to type as many words as possible.\n", MAX_TIME);
    printf("Each correct word will earn you 1 point.\n");
    printf("Good luck and have fun!\n\n");

    for (int i = 0; i < num_words && i < MAX_TIME; i++) {
        printf("%s ", words[i].text);
        fflush(stdout);

        char input[MAX_WORD_LENGTH + 1];
        fgets(input, MAX_WORD_LENGTH, stdin);

        if (strcmp(input, words[i].text) == 0) {
            score++;
        } else {
            missed_words++;
        }
    }

    printf("\nTime's up! You typed %d words correctly and missed %d.\n", score, missed_words);

    return 0;
}