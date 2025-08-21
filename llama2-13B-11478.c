//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: random
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_LENGTH 1024
#define MIN_LENGTH 5

int main() {
    srand(time(NULL));
    char text[MAX_LENGTH];
    int len = rand() % (MAX_LENGTH - MIN_LENGTH) + MIN_LENGTH;
    for (int i = 0; i < len; i++) {
        text[i] = 'a' + (rand() % 26);
    }
    text[len] = '\0';

    // Replace some words with random synonyms
    for (int i = 0; i < len; i++) {
        if (text[i] == 'i') {
            text[i] = 'e';
        } else if (text[i] == 't') {
            text[i] = 'r';
        } else if (text[i] == 'n') {
            text[i] = 's';
        }
    }

    // Add some random punctuation
    for (int i = 0; i < len; i++) {
        if (text[i] != ' ' && text[i] != '\n') {
            if (rand() % 2) {
                text[i] = '!';
            } else {
                text[i] = '?';
            }
        }
    }

    // Reverse the text
    for (int i = 0; i < len / 2; i++) {
        char temp = text[i];
        text[i] = text[len - i - 1];
        text[len - i - 1] = temp;
    }

    // Print the final text
    printf("%s\n", text);

    return 0;
}