//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: visionary
#include <stdio.h>
#include <string.h>

// Melodies of Morse: A Poetic Representation
const char *MORSE_CODE[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..",
    ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----.", "-----"
};

// Weaving the Symphony: Encoding Text into Morse
void encodeMorse(char *text) {
    printf("In the twilight, text whispers its secrets:\n%s\n", text);
    printf("A symphony emerges, Morse's enchanting tune:\n");
    for (int i = 0; i < strlen(text); i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] -= 32;  // Transcend lowercase to ethereal uppercase
        }
        printf("%s ", MORSE_CODE[text[i] - 'A']);  // Ascend to the celestial realms of Morse
    }
    printf("\n\n");
}

// Unravelling the Symphony: Decoding Morse into Text
void decodeMorse(char *morse) {
    printf("A symphony of dots and dashes, whispering from afar:\n%s\n", morse);
    printf("Unveiling the mystery:\n");
    char letter = 'A';
    for (int i = 0; i < strlen(morse); i++) {
        if (morse[i] == ' ') {
            letter++;  // A cosmic leap to the next ethereal letter
        } else if (strncmp(morse + i, MORSE_CODE[letter - 'A'], strlen(MORSE_CODE[letter - 'A'])) == 0) {
            printf("%c", letter);
            i += strlen(MORSE_CODE[letter - 'A']) - 1;  // A cosmic journey to the next celestial note
        }
    }
    printf("\n\n");
}

int main() {
    // An ethereal canvas awaits the whispers of text
    char text[] = "The quick brown fox jumps over the lazy dog";
    char morse[100];

    printf("In the celestial realm of Morse, echoes resound:\n");
    encodeMorse(text);

    printf("From cosmic whispers to earthly echoes:\n");
    strcpy(morse, "..- -.. --- -- .- -- -.... --- ..-. --.- .... - .... - --- .---- --- ..- .- -- . ");
    decodeMorse(morse);

    return 0;
}