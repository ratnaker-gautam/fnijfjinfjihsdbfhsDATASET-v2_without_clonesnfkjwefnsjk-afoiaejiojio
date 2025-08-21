//Gemma-7B DATASET v1.0 Category: Spell checking ; Style: multiplayer
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct Word {
    char *word;
    int score;
} Word;

Word words[MAX_WORDS];

void addWord(char *word, int score) {
    int i = 0;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].word == NULL) {
            words[i].word = strdup(word);
            words[i].score = score;
            return;
        }
    }
    printf("Error: word limit exceeded.\n");
}

int main() {
    char word[20];
    int score = 0;

    // Initialize the words array
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word = NULL;
        words[i].score = 0;
    }

    // Start the game loop
    while (1) {
        // Get the word from the player
        printf("Enter a word: ");
        scanf("%s", word);

        // Check if the word is already in the dictionary
        int found = 0;
        for (int i = 0; i < MAX_WORDS; i++) {
            if (strcmp(words[i].word, word) == 0) {
                found = 1;
                break;
            }
        }

        // If the word is not found, add it to the dictionary
        if (!found) {
            addWord(word, score);
        }

        // Calculate the score for the word
        score = 0;
        for (int i = 0; i < strlen(word); i++) {
            switch (word[i]) {
                case 'a':
                case 'e':
                case 'i':
                case 'o':
                case 'u':
                    score++;
                    break;
                case 'A':
                case 'E':
                case 'I':
                case 'O':
                case 'U':
                    score++;
                    break;
            }
        }

        // Print the score for the word
        printf("Your score for the word %s is %d.\n", word, score);

        // Check if the player wants to continue
        char continue_answer;
        printf("Do you want to continue playing? (Y/N): ");
        scanf("%c", &continue_answer);

        // If the player does not want to continue, end the game
        if (continue_answer != 'Y') {
            break;
        }
    }

    return 0;
}