//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 10

char *words[MAX_NUM_WORDS];
int num_words = 0;

void load_words() {
    FILE *fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open words file!\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (strlen(line) > 0 && isalpha(line[0])) {
            words[num_words++] = strdup(line);
        }
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));

    load_words();

    int word_index = rand() % num_words;
    char *word = words[word_index];

    printf("Type the following word as fast as you can:\n");
    printf("%s\n", word);

    int start_time = clock();
    char input[MAX_WORD_LENGTH];
    scanf("%s", input);
    int end_time = clock();

    int word_length = strlen(word);
    int correct_chars = 0;
    for (int i = 0; i < word_length; i++) {
        if (tolower(input[i]) == tolower(word[i])) {
            correct_chars++;
        }
    }

    int elapsed_time = end_time - start_time;
    int wpm = (word_length * 60) / (elapsed_time / (double)CLOCKS_PER_SEC);

    printf("\nYou typed %d correct characters out of %d (%d%%).\n", correct_chars, word_length, (int)((double)correct_chars / word_length * 100));
    printf("Your typing speed is %d words per minute.\n", wpm);

    return 0;
}