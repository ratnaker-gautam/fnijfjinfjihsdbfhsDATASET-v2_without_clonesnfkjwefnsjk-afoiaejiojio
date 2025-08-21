//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define MAX_STRING_LENGTH 100

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

struct word words[MAX_WORDS];
int num_words = 0;

void load_words() {
    FILE *file;
    char line[MAX_STRING_LENGTH];
    char word[MAX_WORD_LENGTH];
    int length = 0;

    file = fopen("words.txt", "r");
    if (!file) {
        printf("Error opening words file.\n");
        exit(1);
    }

    while (fgets(line, MAX_STRING_LENGTH, file)) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            int i = 0;
            while (isalpha(word[i])) {
                i++;
            }
            words[num_words].length = i;
            strncpy(words[num_words].word, word, i);
            num_words++;
            if (num_words >= MAX_WORDS) {
                break;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

int main() {
    srand(time(NULL));
    load_words();

    int score = 0;
    int mistakes = 0;
    int time_left = 60;

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will have 60 seconds to type as many words as possible.\n");
    printf("Press enter when you are ready to begin.\n");
    getchar();

    while (time_left > 0 && num_words > 0) {
        int word_index = rand() % num_words;
        printf("%s", words[word_index].word);

        char input[MAX_STRING_LENGTH];
        fgets(input, MAX_STRING_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        int input_length = strlen(input);
        int word_length = words[word_index].length;

        if (input_length == word_length && strcasecmp(input, words[word_index].word) == 0) {
            score++;
        } else {
            mistakes++;
        }

        num_words--;
        time_left--;
    }

    printf("\nTime's up! Here are your results:\n");
    printf("Score: %d\n", score);
    printf("Mistakes: %d\n", mistakes);
    printf("Words per minute: %d\n", (score * 60) / (time_left * num_words));

    return 0;
}