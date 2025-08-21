//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LEN 100
#define MAGIC_WORD "SORRY"

int main() {
    char magic_detected = 0;
    char word[MAX_LEN];

    // Print a curious message
    printf("Welcome to the curious world of C programming! \n");

    // Ask the user for their name
    printf("What's your name? ");
    fgets(word, MAX_LEN, stdin);

    // Check if the user said "SORRY"
    if (strcmp(word, MAGIC_WORD) == 0) {
        magic_detected = 1;
    }

    // Print a curious message based on the user's name and the magic detection
    printf("Hello %s! You have entered a curious world of C programming. \n", word);
    if (magic_detected) {
        printf("You said the magic word, so I will give you a special treat. \n");
    } else {
        printf("You didn't say the magic word, so I will give you a mischievous trick. \n");
    }

    // Print a curious fact about C programming
    printf("Did you know that C is the only programming language that can make you cry? \n");

    // Ask the user for their favorite C programming topic
    printf("What's your favorite C programming topic? ");
    fgets(word, MAX_LEN, stdin);

    // Print a curious message based on the user's answer
    if (strcmp(word, "arrays") == 0) {
        printf("Arrays are like magic boxes that can hold any number of items. \n");
    } else if (strcmp(word, "pointers") == 0) {
        printf("Pointers are like magic wands that can point to anything. \n");
    } else {
        printf("You said %s, but I don't think that's a real C programming topic. \n", word);
    }

    return 0;
}