//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check if a character is a vowel
int is_vowel(char c) {
    return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
}

// Function to check if a word is a palindrome
int is_palindrome(char *word) {
    int len = strlen(word);
    for (int i = 0; i < len / 2; i++) {
        if (tolower(word[i])!= tolower(word[len - i - 1])) {
            return 0;
        }
    }
    return 1;
}

// Function to play the C Table Game
void play_game(char *word) {
    printf("Enter a word: ");
    fgets(word, 100, stdin);
    word[strcspn(word, "\n")] = '\0'; // Remove newline character
    
    int vowels = 0;
    for (int i = 0; word[i]!= '\0'; i++) {
        if (is_vowel(word[i])) {
            vowels++;
        }
    }
    
    if (vowels >= 3) {
        printf("You win!\n");
    } else {
        printf("You lose.\n");
    }
    
    if (is_palindrome(word)) {
        printf("The word '%s' is a palindrome.\n", word);
    } else {
        printf("The word '%s' is not a palindrome.\n", word);
    }
}

int main() {
    char word[100];
    play_game(word);
    return 0;
}