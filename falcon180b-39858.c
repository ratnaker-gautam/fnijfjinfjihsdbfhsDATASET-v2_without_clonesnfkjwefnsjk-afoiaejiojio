//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to tokenize a string into words
void tokenize(char* str, char words[][100]) {
    char* token = strtok(str, ",.!?;:");
    int i = 0;
    while (token!= NULL) {
        strcpy(words[i], token);
        i++;
        token = strtok(NULL, ",.!?;:");
    }
}

// Function to calculate the frequency of each word in a string
void word_frequency(char words[][100], int freq[][100]) {
    int i, j;
    for (i = 0; i < 100; i++) {
        freq[i][0] = 0;
    }
    for (i = 0; i < 100; i++) {
        if (words[i][0]!= '\0') {
            for (j = 0; j < 100; j++) {
                if (strcmp(words[i], words[j]) == 0) {
                    freq[j][0]++;
                    break;
                }
            }
        }
    }
}

// Function to check if a string is spam or not
int is_spam(int freq[][100]) {
    int i, j;
    for (i = 0; i < 100; i++) {
        if (freq[i][0] > 3) {
            return 1;
        }
    }
    return 0;
}

// Main function
int main() {
    char input[1000];
    char words[100][100];
    int freq[100][100];
    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);
    tokenize(input, words);
    word_frequency(words, freq);
    if (is_spam(freq)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }
    return 0;
}