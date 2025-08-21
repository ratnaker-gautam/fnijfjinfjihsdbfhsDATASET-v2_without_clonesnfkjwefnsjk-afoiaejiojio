//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 1024
#define DOT "."
#define DASH "-"
#define SPACE " "
#define NEWLINE "\n"
#define SEPARATOR " / "

const char* morse_code[] = {
    "A", ".-", "B", "-...", "C", "-.-.",
    "D", "-..", "E", ".",
    "F", "..-.", "G", "--.", "H", "....", "I", "..", "J", ".---",
    "K", "-.-", "L", ".-..", "M", "--", "N", "-.",
    "O", "---", "P", ".--.", "Q", "--.-", "R", ".-.", "S", "...",
    "T", "-", "U", "..-", "V", "...-", "W", ".--", "X", "-..-",
    "Y", "-.--", "Z", "--..",
    "0", "-----", "1", ".----", "2", "..---", "3", "...--",
    "4", "....-", "5", ".....", "6", "-....", "7", "--...",
    "8", "---..", "9", "----.",
    ".", ".-.-.-", ",", "--..--", "?", "..--..", "'", ".----.",
    "!", "-.-.--", "/ ", "-..-.", "(", "-.--.", ") ", "-.--.-",
    "&", ".-...", ":", "---...", ";", "-.-.-.", "=", "-...-",
    "+", ".-.-.", "-", "-....-", "_", "..--.-", "\"", ".-..-.",
    "$", "...-..-", "@", ".--.-."
};

void display_infinity() {
    printf("Inside the world of Morse, shadows dance,\n"
           "Where every letter is a distant star,\n"
           "And dots and dashes twirl in a trance,\n"
           "Unlocking secrets of the world from afar...\n\n");
}

void convert_to_morse(const char* input) {
    for (const char* ptr = input; *ptr != '\0'; ++ptr) {
        char ch = toupper(*ptr);
        int found = 0;

        for (size_t i = 0; i < sizeof(morse_code) / sizeof(morse_code[0]) / 2; ++i) {
            if (morse_code[i * 2][0] == ch) {
                printf("%s ", morse_code[i * 2 + 1]);
                found = 1;
                break;
            }
        }

        if (!found && ch == ' ') {
            printf("%s", SEPARATOR);
        } else if (!found) {
            printf("?");
        }
    }

    printf("%s", NEWLINE);
}

int main() {
    char input[MAX_STRING_LENGTH];

    display_infinity();
    printf("Enter your text, and let the cosmic conversion begin:\n");

    while (fgets(input, sizeof(input), stdin)) {
        if (strchr(input, '\n') == NULL) {
            printf("Too long! Enter something shorter next time.\n");
            while (getchar() != '\n'); // flush input buffer
            continue;
        }

        printf("Your text: \"%s\"\nMorse Code: ", input);
        convert_to_morse(input);
        printf("Another journey awaits, or shall we pause?\n");
    }

    printf("Ah, as the stars twinkle out, we must bid farewell, till next we meet.\n");

    return 0;
}