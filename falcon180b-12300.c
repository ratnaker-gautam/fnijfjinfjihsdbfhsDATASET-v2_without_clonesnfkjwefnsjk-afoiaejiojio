//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: careful
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    char input[100000];
    char word[MAX_WORD_LENGTH];
    int count = 0;
    struct WordFrequency frequencies[MAX_WORDS];

    printf("Enter the text: ");
    fgets(input, sizeof(input), stdin);

    char* token = strtok(input, ",.?!;:");
    while (token!= NULL) {
        count++;
        if (count == MAX_WORDS) {
            printf("Reached maximum number of words.\n");
            break;
        }
        strcpy(word, token);
        for (int i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }
        int found = 0;
        for (int i = 0; i < count; i++) {
            if (strcmp(word, frequencies[i].word) == 0) {
                frequencies[i].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(frequencies[count].word, word);
            frequencies[count].count = 1;
            count++;
        }
        token = strtok(NULL, ",.?!;:");
    }

    printf("Word count:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }

    return 0;
}