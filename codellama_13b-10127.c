//Code Llama-13B DATASET v1.0 Category: Text to ASCII art generator ; Style: optimized
// Unique C Text to ASCII art generator example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STR_LEN 100

// ASCII art characters
char *chars[10] = {"A", "B", "C", "D", "E", "F", "G", "H", "I", "J"};

// Function to convert text to ASCII art
void text_to_ascii(char *text, int *ascii_arr) {
    int i, j;
    for (i = 0; i < strlen(text); i++) {
        for (j = 0; j < 10; j++) {
            if (tolower(text[i]) == tolower(chars[j][0])) {
                ascii_arr[i] = j;
                break;
            }
        }
    }
}

// Function to print ASCII art
void print_ascii(int *ascii_arr) {
    int i, j;
    for (i = 0; i < strlen(ascii_arr); i++) {
        for (j = 0; j < 10; j++) {
            if (ascii_arr[i] == j) {
                printf("%c", chars[j][0]);
                break;
            }
        }
    }
    printf("\n");
}

int main() {
    char text[MAX_STR_LEN];
    int ascii_arr[MAX_STR_LEN];

    // Get input text
    printf("Enter text: ");
    fgets(text, MAX_STR_LEN, stdin);

    // Convert text to ASCII art
    text_to_ascii(text, ascii_arr);

    // Print ASCII art
    print_ascii(ascii_arr);

    return 0;
}