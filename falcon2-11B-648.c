//Falcon2-11B DATASET v1.0 Category: Alien Language Translator ; Style: single-threaded
#include <stdio.h>
#include <string.h>

#define MAX_LEN 100

int main() {
    char sentence[MAX_LEN];
    char translated[MAX_LEN];

    printf("Enter a sentence in the alien language: ");
    fgets(sentence, MAX_LEN, stdin);

    for (int i = 0; i < strlen(sentence); i++) {
        if (sentence[i] == 'A') {
            translated[i] = 'a';
        } else if (sentence[i] == 'B') {
            translated[i] = 'b';
        } else if (sentence[i] == 'C') {
            translated[i] = 'c';
        } else if (sentence[i] == 'D') {
            translated[i] = 'd';
        } else if (sentence[i] == 'E') {
            translated[i] = 'e';
        } else if (sentence[i] == 'F') {
            translated[i] = 'f';
        } else if (sentence[i] == 'G') {
            translated[i] = 'g';
        } else if (sentence[i] == 'H') {
            translated[i] = 'h';
        } else if (sentence[i] == 'I') {
            translated[i] = 'i';
        } else if (sentence[i] == 'J') {
            translated[i] = 'j';
        } else if (sentence[i] == 'K') {
            translated[i] = 'k';
        } else if (sentence[i] == 'L') {
            translated[i] = 'l';
        } else if (sentence[i] == 'M') {
            translated[i] ='m';
        } else if (sentence[i] == 'N') {
            translated[i] = 'n';
        } else if (sentence[i] == 'O') {
            translated[i] = 'o';
        } else if (sentence[i] == 'P') {
            translated[i] = 'p';
        } else if (sentence[i] == 'Q') {
            translated[i] = 'q';
        } else if (sentence[i] == 'R') {
            translated[i] = 'r';
        } else if (sentence[i] == 'S') {
            translated[i] ='s';
        } else if (sentence[i] == 'T') {
            translated[i] = 't';
        } else if (sentence[i] == 'U') {
            translated[i] = 'u';
        } else if (sentence[i] == 'V') {
            translated[i] = 'v';
        } else if (sentence[i] == 'W') {
            translated[i] = 'w';
        } else if (sentence[i] == 'X') {
            translated[i] = 'x';
        } else if (sentence[i] == 'Y') {
            translated[i] = 'y';
        } else if (sentence[i] == 'Z') {
            translated[i] = 'z';
        }
    }

    printf("Translated sentence: %s\n", translated);

    return 0;
}