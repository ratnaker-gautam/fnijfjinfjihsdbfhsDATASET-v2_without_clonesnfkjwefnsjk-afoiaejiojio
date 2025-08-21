//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100

// Function to remove non-alphanumeric characters from a string
void removeNonAlphanumeric(char* str) {
    int i, j;

    for (i = 0, j = 0; str[i]!= '\0'; i++) {
        if (isalnum(str[i])) {
            str[j++] = tolower(str[i]);
        }
    }

    str[j] = '\0';
}

// Function to count the frequency of a word in a string
int countFrequency(char* str, char* word) {
    int count = 0;
    char* token;

    token = strtok(str, " ");
    while (token!= NULL) {
        if (strcmp(token, word) == 0) {
            count++;
        }
        token = strtok(NULL, " ");
    }

    return count;
}

// Function to display the top 10 most frequent words in a string
void displayTopWords(char* str, int topN) {
    int i, j, freq;
    char* word;
    struct WordFreq {
        char word[MAX_WORD_LEN];
        int freq;
    } topWords[topN];

    for (i = 0; i < topN; i++) {
        topWords[i].word[0] = '\0';
        topWords[i].freq = 0;
    }

    for (i = 0; str[i]!= '\0'; i++) {
        if (isspace(str[i])) {
            word = strtok(&str[i], " ");
            removeNonAlphanumeric(word);
            for (j = 0; j < topN; j++) {
                if (topWords[j].freq < countFrequency(str, word)) {
                    strcpy(topWords[j].word, word);
                    topWords[j].freq = countFrequency(str, word);
                    break;
                }
            }
        }
    }

    printf("Top %d most frequent words:\n", topN);
    for (i = 0; i < topN; i++) {
        if (topWords[i].word[0]!= '\0') {
            printf("%s: %d\n", topWords[i].word, topWords[i].freq);
        }
    }
}

// Main function to read input string and call displayTopWords function
int main() {
    char str[1000];

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    displayTopWords(str, 10);

    return 0;
}