//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define MAX_LEN 1024
#define CHAR_COUNT 26

int main() {
    char text[MAX_LEN];
    int i, j, k, l;
    long int count[CHAR_COUNT];
    char freq[CHAR_COUNT];

    // Read the text from the user
    printf("Enter a text: ");
    fgets(text, MAX_LEN, stdin);

    // Initialize the frequency array
    for (i = 0; i < CHAR_COUNT; i++) {
        count[i] = 0;
    }

    // Count the frequency of each character
    for (i = 0; i < strlen(text); i++) {
        for (j = 0; j < CHAR_COUNT; j++) {
            if (text[i] == (j + 'a')) {
                count[j]++;
                break;
            }
        }
    }

    // Calculate the most frequent character
    int max_freq = 0;
    char max_char = 'a';
    for (i = 0; i < CHAR_COUNT; i++) {
        if (count[i] > max_freq) {
            max_freq = count[i];
            max_char = (i + 'a');
        }
    }

    // Print the most frequent character
    printf("The most frequent character is: %c\n", max_char);

    // Print the frequency distribution
    for (i = 0; i < CHAR_COUNT; i++) {
        printf("%c: %ld\n", (i + 'a'), count[i]);
    }

    return 0;
}