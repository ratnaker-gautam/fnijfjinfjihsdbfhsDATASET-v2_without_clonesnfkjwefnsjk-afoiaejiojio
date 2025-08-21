//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: visionary
#include <stdio.h>
#include <string.h>

#define MORSE_CODE_LEN 5

int main() {
    char text[100];
    char morse_code[100];

    printf("Enter text: ");
    fgets(text, 100, stdin);

    for (int i = 0; i < strlen(text); i++) {
        if (text[i] == 'a') {
            strcat(morse_code, ".-");
        } else if (text[i] == 'b') {
            strcat(morse_code, "-...");
        } else if (text[i] == 'c') {
            strcat(morse_code, "-.-.");
        } else if (text[i] == 'd') {
            strcat(morse_code, "-..");
        } else if (text[i] == 'e') {
            strcat(morse_code, ".");
        } else if (text[i] == 'f') {
            strcat(morse_code, "..-.");
        } else if (text[i] == 'g') {
            strcat(morse_code, "--.");
        } else if (text[i] == 'h') {
            strcat(morse_code, "....");
        } else if (text[i] == 'i') {
            strcat(morse_code, "..");
        } else if (text[i] == 'j') {
            strcat(morse_code, ".---");
        } else if (text[i] == 'k') {
            strcat(morse_code, "-.-");
        } else if (text[i] == 'l') {
            strcat(morse_code, ".-..");
        } else if (text[i] == 'm') {
            strcat(morse_code, "--");
        } else if (text[i] == 'n') {
            strcat(morse_code, "-.");
        } else if (text[i] == 'o') {
            strcat(morse_code, "---");
        } else if (text[i] == 'p') {
            strcat(morse_code, ".--.");
        } else if (text[i] == 'q') {
            strcat(morse_code, "--.-");
        } else if (text[i] == 'r') {
            strcat(morse_code, ".-.");
        } else if (text[i] == 's') {
            strcat(morse_code, "...");
        } else if (text[i] == 't') {
            strcat(morse_code, "-");
        } else if (text[i] == 'u') {
            strcat(morse_code, "..-");
        } else if (text[i] == 'v') {
            strcat(morse_code, "...-");
        } else if (text[i] == 'w') {
            strcat(morse_code, ".--");
        } else if (text[i] == 'x') {
            strcat(morse_code, "-..-");
        } else if (text[i] == 'y') {
            strcat(morse_code, "-.--");
        } else if (text[i] == 'z') {
            strcat(morse_code, "--..");
        } else if (text[i] == '1') {
            strcat(morse_code, ".----");
        } else if (text[i] == '2') {
            strcat(morse_code, "..---");
        } else if (text[i] == '3') {
            strcat(morse_code, "...--");
        } else if (text[i] == '4') {
            strcat(morse_code, "....-");
        } else if (text[i] == '5') {
            strcat(morse_code, ".....");
        } else if (text[i] == '6') {
            strcat(morse_code, "-....");
        } else if (text[i] == '7') {
            strcat(morse_code, "--...");
        } else if (text[i] == '8') {
            strcat(morse_code, "---..");
        } else if (text[i] == '9') {
            strcat(morse_code, "----.");
        } else if (text[i] == '0') {
            strcat(morse_code, "-----");
        } else {
            strcat(morse_code, " ");
        }
    }

    printf("Morse code: %s\n", morse_code);

    return 0;
}