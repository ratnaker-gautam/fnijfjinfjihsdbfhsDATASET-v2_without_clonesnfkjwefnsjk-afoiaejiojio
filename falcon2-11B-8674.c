//Falcon2-11B DATASET v1.0 Category: Alien Language Translator ; Style: lively
#include <stdio.h>
#include <string.h>

#define MAX_LEN 100

void translate_alien(char *phrase) {
    char alien_phrase[MAX_LEN];
    int i;
    
    for (i = 0; i < strlen(phrase); i++) {
        if (phrase[i] == 'a' || phrase[i] == 'e' || phrase[i] == 'i' || phrase[i] == 'o' || phrase[i] == 'u') {
            alien_phrase[i] = 'a';
        } else if (phrase[i] == 'b' || phrase[i] == 'c' || phrase[i] == 'd' || phrase[i] == 'f' || phrase[i] == 'g' || phrase[i] == 'h' || phrase[i] == 'j' || phrase[i] == 'k' || phrase[i] == 'l' || phrase[i] =='m' || phrase[i] == 'n' || phrase[i] == 'p' || phrase[i] == 'q' || phrase[i] == 'r' || phrase[i] =='s' || phrase[i] == 't' || phrase[i] == 'v' || phrase[i] == 'w' || phrase[i] == 'x' || phrase[i] == 'y' || phrase[i] == 'z') {
            alien_phrase[i] = 'b';
        } else {
            alien_phrase[i] = phrase[i];
        }
    }
    
    printf("Alien Language: %s\n", alien_phrase);
}

void translate_english(char *phrase) {
    char english_phrase[MAX_LEN];
    int i;
    
    for (i = 0; i < strlen(phrase); i++) {
        if (phrase[i] == 'a' || phrase[i] == 'e' || phrase[i] == 'i' || phrase[i] == 'o' || phrase[i] == 'u') {
            english_phrase[i] = 'a';
        } else if (phrase[i] == 'b' || phrase[i] == 'c' || phrase[i] == 'd' || phrase[i] == 'f' || phrase[i] == 'g' || phrase[i] == 'h' || phrase[i] == 'j' || phrase[i] == 'k' || phrase[i] == 'l' || phrase[i] =='m' || phrase[i] == 'n' || phrase[i] == 'p' || phrase[i] == 'q' || phrase[i] == 'r' || phrase[i] =='s' || phrase[i] == 't' || phrase[i] == 'v' || phrase[i] == 'w' || phrase[i] == 'x' || phrase[i] == 'y' || phrase[i] == 'z') {
            english_phrase[i] = 'b';
        } else {
            english_phrase[i] = phrase[i];
        }
    }
    
    printf("English Language: %s\n", english_phrase);
}

int main() {
    char phrase[MAX_LEN];
    
    printf("Enter a phrase: ");
    fgets(phrase, MAX_LEN, stdin);
    phrase[strcspn(phrase, "\n")] = '\0'; // Remove trailing newline
    
    translate_alien(phrase);
    translate_english(phrase);
    
    return 0;
}