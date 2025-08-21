//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

void welcomeMessage() {
    printf("Welcome to the Multiplayer String Manipulation Game!\n");
    printf("Two players will enter their names and perform string operations.\n");
}

void getPlayerNames(char *player1, char *player2) {
    printf("Enter the name of Player 1: ");
    fgets(player1, MAX_LENGTH, stdin);
    player1[strcspn(player1, "\n")] = 0;  // remove newline

    printf("Enter the name of Player 2: ");
    fgets(player2, MAX_LENGTH, stdin);
    player2[strcspn(player2, "\n")] = 0;  // remove newline
}

void stringConcatenation(char *player1, char *player2, char *result) {
    strcpy(result, player1);
    strcat(result, player2);
    printf("Concatenation Result: %s\n", result);
}

void stringComparison(char *player1, char *player2) {
    int cmpResult = strcmp(player1, player2);
    if (cmpResult == 0) {
        printf("Both players have the same name!\n");
    } else if (cmpResult < 0) {
        printf("%s comes before %s lexicographically.\n", player1, player2);
    } else {
        printf("%s comes after %s lexicographically.\n", player1, player2);
    }
}

void reverseString(char *str) {
    int length = strlen(str);
    char reversed[MAX_LENGTH];
    for (int i = 0; i < length; i++) {
        reversed[i] = str[length - i - 1];
    }
    reversed[length] = '\0';
    printf("Reversed String: %s\n", reversed);
}

void findSubstring(char *str, char *substr) {
    if (strstr(str, substr) != NULL) {
        printf("\"%s\" is found in the string.\n", substr);
    } else {
        printf("\"%s\" is not found in the string.\n", substr);
    }
}

int main() {
    char player1[MAX_LENGTH];
    char player2[MAX_LENGTH];
    char concatenated[MAX_LENGTH * 2];

    welcomeMessage();
    getPlayerNames(player1, player2);

    stringConcatenation(player1, player2, concatenated);
    stringComparison(player1, player2);

    printf("Reversing Player 1's name:\n");
    reverseString(player1);
    
    printf("Reversing Player 2's name:\n");
    reverseString(player2);

    char substring[MAX_LENGTH];
    printf("Enter a substring to search in Player 1's name: ");
    fgets(substring, MAX_LENGTH, stdin);
    substring[strcspn(substring, "\n")] = 0; // remove newline

    findSubstring(player1, substring);
    
    printf("Enter a substring to search in Player 2's name: ");
    fgets(substring, MAX_LENGTH, stdin);
    substring[strcspn(substring, "\n")] = 0; // remove newline

    findSubstring(player2, substring);
    
    printf("\nThank you for playing the String Manipulation Game!\n");
    return 0;
}