//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 50
#define NUM_ANAGRAMS 5

void generateAnagram(char source[], char anagram[]) {
    int i, j, length = strlen(source);
    char temp;

    for (i = 0; i < length / 2; i++) {
        j = length - i - 1;
        temp = source[i];
        source[i] = source[j];
        source[j] = temp;
        temp = anagram[i];
        anagram[i] = anagram[j];
        anagram[j] = temp;
    }

    for (i = 0; i < length; i++) {
        if (source[i] != anagram[i]) {
            i = length;
            break;
        }
    }

    if (i == length)
        printf("Anagram generated: %s\n", anagram);
}

int main() {
    char input[MAX_LENGTH];
    char anagrams[NUM_ANAGRAMS][MAX_LENGTH];
    int i;

    srand(time(NULL));

    printf("Enter a word: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    for (i = 0; i < NUM_ANAGRAMS; i++) {
        strcpy(anagrams[i], input);
        generateAnagram(input, anagrams[i]);
    }

    printf("\nOriginal word: %s", input);

    for (i = 0; i < NUM_ANAGRAMS; i++) {
        if (strcmp(input, anagrams[i]) != 0)
            printf("\nAnagram %d: %s", i + 1, anagrams[i]);
    }

    return 0;
}