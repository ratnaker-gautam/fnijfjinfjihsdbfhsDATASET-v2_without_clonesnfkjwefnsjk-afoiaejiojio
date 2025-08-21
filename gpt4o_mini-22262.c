//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_MSG_SIZE 1024

// Morse Code Table for each alphanumeric character
const char *morseCode[] = {
    ".-",   // A
    "-...", // B
    "-.-.", // C
    "-..",  // D
    ".",    // E
    "..-.", // F
    "--.",  // G
    "....", // H
    "..",   // I
    ".---", // J
    "-.-",  // K
    ".-..", // L
    "--",   // M
    "-.",   // N
    "---",  // O
    ".--.", // P
    "--.-", // Q
    ".-.",  // R
    "...",  // S
    "-",    // T
    "..-",  // U
    "...-", // V
    ".--",  // W
    "-..-", // X
    "-.--", // Y
    "--..", // Z
    "-----",// 0
    ".----",// 1
    "..---",// 2
    "...--",// 3
    "....-",// 4
    ".....",// 5
    "-....",// 6
    "--...",// 7
    "---..",// 8
    "----.",// 9
    " ",    // SPACE
};

char getMorseCharacter(const char c) {
    if (isalpha(c)) {
        return toupper(c) - 'A';
    } else if (isdigit(c)) {
        return c - '0' + 26; // offset for numbers
    }
    return 36; // SPACE
}

void printMorse(const char *message) {
    printf("⎣⊘♬ CyberPunk Morse Conversion Machine ♬⊘⎦\n");
    printf("⟆- - - - - - - - - - - - - - - - - - - - -⟅\n\n");
    
    for (size_t i = 0; i < strlen(message); i++) {
        char index = getMorseCharacter(message[i]);

        if (index < 36) { // Valid character
            printf("%c: %s\n", message[i], morseCode[index]);
            usleep(100000); // Simulate processing delay
        } else {
            printf("%c: INVALID CHARACTER\n", message[i]);
        }
    }
    
    printf("\n⟆- - - - - - - - - - - - - - - - - - - - -⟅\n");
    printf("⎣⊘♬ Transmission Complete ♬⊘⎦\n");
}

int main() {
    char message[MAX_MSG_SIZE];
    
    printf("⎣⊘♬ Enter your message to convert to Morse Code (max %d chars) ♬⊘⎦\n", MAX_MSG_SIZE - 1);
    
    printf("> ");
    fgets(message, MAX_MSG_SIZE, stdin);
    
    // Remove newline character from input
    message[strcspn(message, "\n")] = 0;
    
    printMorse(message);

    return 0;
}