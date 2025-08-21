//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAGIC_NUMBER 100

// Function to check if a word is misspelled
int is_misspelled(const char *word) {
    int i, j, misspelled = 0;
    for (i = 0; word[i] != '\0'; i++) {
        if (islower(word[i])) {
            for (j = 0; j < MAGIC_NUMBER; j++) {
                if (word[i] == 'a' + j) {
                    misspelled++;
                    break;
                }
            }
        }
    }
    return misspelled;
}

// Function to check if a sentence is correct
int check_sentence(const char *sentence) {
    int i, misspelled = 0;
    for (i = 0; sentence[i] != '\0'; i++) {
        if (is_misspelled(sentence + i) > 0) {
            misspelled++;
        }
    }
    return misspelled;
}

int main() {
    char sentence[100];
    printf("Enter a sentence: ");
    fgets(sentence, 100, stdin);

    int mistakes = check_sentence(sentence);
    if (mistakes == 0) {
        printf("Well done! Your sentence is spell-free!\n");
    } else {
        printf("Oops! I found %d mistakes in your sentence:\n", mistakes);
        char *word = sentence;
        while (*word != '\0') {
            printf("%s is misspelled\n", word);
            word++;
        }
    }
    return 0;
}