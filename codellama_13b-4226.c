//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: systematic
#include <stdio.h>
#include <string.h>

int main() {
    char text[100];
    char morse_code[100];
    int i, j;

    printf("Enter a text: ");
    scanf("%s", text);

    for (i = 0, j = 0; text[i] != '\0'; i++) {
        if (text[i] == 'a' || text[i] == 'A') {
            morse_code[j++] = '.-';
        } else if (text[i] == 'b' || text[i] == 'B') {
            morse_code[j++] = '-...';
        } else if (text[i] == 'c' || text[i] == 'C') {
            morse_code[j++] = '-.-.';
        } else if (text[i] == 'd' || text[i] == 'D') {
            morse_code[j++] = '-..';
        } else if (text[i] == 'e' || text[i] == 'E') {
            morse_code[j++] = '.';
        } else if (text[i] == 'f' || text[i] == 'F') {
            morse_code[j++] = '..-.';
        } else if (text[i] == 'g' || text[i] == 'G') {
            morse_code[j++] = '--.';
        } else if (text[i] == 'h' || text[i] == 'H') {
            morse_code[j++] = '....';
        } else if (text[i] == 'i' || text[i] == 'I') {
            morse_code[j++] = '..';
        } else if (text[i] == 'j' || text[i] == 'J') {
            morse_code[j++] = '.---';
        } else if (text[i] == 'k' || text[i] == 'K') {
            morse_code[j++] = '-.-';
        } else if (text[i] == 'l' || text[i] == 'L') {
            morse_code[j++] = '.-..';
        } else if (text[i] == 'm' || text[i] == 'M') {
            morse_code[j++] = '--';
        } else if (text[i] == 'n' || text[i] == 'N') {
            morse_code[j++] = '-.';
        } else if (text[i] == 'o' || text[i] == 'O') {
            morse_code[j++] = '---';
        } else if (text[i] == 'p' || text[i] == 'P') {
            morse_code[j++] = '.--.';
        } else if (text[i] == 'q' || text[i] == 'Q') {
            morse_code[j++] = '--.-';
        } else if (text[i] == 'r' || text[i] == 'R') {
            morse_code[j++] = '.-.';
        } else if (text[i] == 's' || text[i] == 'S') {
            morse_code[j++] = '...';
        } else if (text[i] == 't' || text[i] == 'T') {
            morse_code[j++] = '-';
        } else if (text[i] == 'u' || text[i] == 'U') {
            morse_code[j++] = '..-';
        } else if (text[i] == 'v' || text[i] == 'V') {
            morse_code[j++] = '...-';
        } else if (text[i] == 'w' || text[i] == 'W') {
            morse_code[j++] = '.--';
        } else if (text[i] == 'x' || text[i] == 'X') {
            morse_code[j++] = '-..-';
        } else if (text[i] == 'y' || text[i] == 'Y') {
            morse_code[j++] = '-.--';
        } else if (text[i] == 'z' || text[i] == 'Z') {
            morse_code[j++] = '--..';
        } else if (text[i] == '1') {
            morse_code[j++] = '.----';
        } else if (text[i] == '2') {
            morse_code[j++] = '..---';
        } else if (text[i] == '3') {
            morse_code[j++] = '...--';
        } else if (text[i] == '4') {
            morse_code[j++] = '....-';
        } else if (text[i] == '5') {
            morse_code[j++] = '.....';
        } else if (text[i] == '6') {
            morse_code[j++] = '-....';
        } else if (text[i] == '7') {
            morse_code[j++] = '--...';
        } else if (text[i] == '8') {
            morse_code[j++] = '---..';
        } else if (text[i] == '9') {
            morse_code[j++] = '----.';
        } else if (text[i] == '0') {
            morse_code[j++] = '-----';
        } else if (text[i] == ' ') {
            morse_code[j++] = '/';
        } else {
            morse_code[j++] = ' ';
        }
    }

    morse_code[j] = '\0';

    printf("Morse code: %s\n", morse_code);

    return 0;
}