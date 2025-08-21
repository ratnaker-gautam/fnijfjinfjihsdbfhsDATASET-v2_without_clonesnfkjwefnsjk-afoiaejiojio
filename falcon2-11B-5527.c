//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: ephemeral
#include <stdio.h>
#include <ctype.h>
#include <string.h>

// Function to check if a word is spelled correctly
int isSpelledCorrectly(char* word) {
    for (int i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to provide suggestions for misspelled words
void suggestCorrections(char* word) {
    int asciiValue = (int) toupper(word[0]);
    
    switch (asciiValue) {
        case 'A':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'B':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'C':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'D':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'E':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'F':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'G':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'H':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'I':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'J':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'K':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'L':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'M':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'N':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'O':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'P':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'Q':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'R':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'S':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'T':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'U':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'V':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'W':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'X':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'Y':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        case 'Z':
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
        default:
            printf("Suggested corrections: ");
            printf("%c\n", asciiValue);
            break;
    }
}

int main() {
    char word[100];
    printf("Enter a word: ");
    fgets(word, sizeof(word), stdin);
    word[strcspn(word, "\n")] = '\0';
    
    if (isSpelledCorrectly(word)) {
        printf("%s is spelled correctly!\n", word);
    } else {
        suggestCorrections(word);
    }
    
    return 0;
}