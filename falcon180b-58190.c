//Falcon-180B DATASET v1.0 Category: Educational ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 500

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char *words[MAX_SENTENCE_LENGTH];
    int num_words = 0;

    // Prompt user to enter a sentence
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Remove newline character from end of sentence
    sentence[strcspn(sentence, "\n")] = '\0';

    // Convert sentence to lowercase
    for (int i = 0; i < strlen(sentence); i++) {
        sentence[i] = tolower(sentence[i]);
    }

    // Split sentence into words
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        if (num_words >= MAX_WORD_LENGTH) {
            printf("Error: sentence contains too many words.\n");
            exit(1);
        }
        words[num_words] = token;
        num_words++;
        token = strtok(NULL, " ");
    }

    // Sort words alphabetically
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (strcmp(words[i], words[j]) > 0) {
                char *temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print sorted words
    printf("Sorted words:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");

    return 0;
}