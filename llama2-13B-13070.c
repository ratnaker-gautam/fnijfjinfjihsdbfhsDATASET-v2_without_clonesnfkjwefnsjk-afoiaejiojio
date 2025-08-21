//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024

int main() {
    int i, j, k, l;
    char word[MAX_LENGTH];
    char sentence[MAX_LENGTH * 10];
    char *p;

    srand(time(NULL));

    printf("Welcome to the Random Text Generator!\n");

    // Generate a random sentence
    for (i = 0; i < 10; i++) {
        strcpy(word, "");
        for (j = 0; j < MAX_LENGTH; j++) {
            p = word;
            k = rand() % 26 + 1;
            *p++ = k + 'a';
            if (k == 'z') {
                k = 'A';
            }
            *p = 0;
            strcat(sentence, word);
        }
        printf("%s\n", sentence);
        sentence[0] = 0;
    }

    // Generate a random word
    for (i = 0; i < 10; i++) {
        strcpy(word, "");
        for (j = 0; j < MAX_LENGTH; j++) {
            p = word;
            k = rand() % 26 + 1;
            *p++ = k + 'a';
            if (k == 'z') {
                k = 'A';
            }
            *p = 0;
            strcat(sentence, word);
        }
        printf("%s\n", sentence);
        sentence[0] = 0;
    }

    return 0;
}