//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 3
#define MAX_TRIES 3
#define DELAY 200000

char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_words;
int tries;

void load_words() {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open words.txt\n");
        exit(1);
    }
    num_words = 0;
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        strcpy(words[num_words], line);
        num_words++;
    }
    fclose(fp);
}

void shuffle_words() {
    int i, j;
    char temp[MAX_WORD_LENGTH];
    for (i = 0; i < num_words; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (strcmp(words[i], words[j]) > 0) {
                strcpy(temp, words[i]);
                strcpy(words[i], words[j]);
                strcpy(words[j], temp);
            }
        }
    }
}

void display_word(int index) {
    int i;
    for (i = 0; i < strlen(words[index]); i++) {
        printf("_");
    }
}

void check_word(int index) {
    int i;
    char input[MAX_WORD_LENGTH];
    printf("Type the word: ");
    fgets(input, MAX_WORD_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';
    for (i = 0; i < strlen(input); i++) {
        input[i] = tolower(input[i]);
    }
    if (strcmp(input, words[index]) == 0) {
        printf("Correct!\n");
    } else {
        printf("Incorrect.\n");
        tries++;
    }
}

int main() {
    int i, score = 0;
    load_words();
    shuffle_words();
    srand(time(NULL));
    for (i = 0; i < num_words; i++) {
        if (tries >= MAX_TRIES) {
            break;
        }
        display_word(i);
        check_word(i);
        usleep(DELAY);
    }
    printf("Your score is: %d\n", score);
    return 0;
}