//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: medieval
#include <stdio.h>
#include <string.h>

// A noble knight's encyclical, wherein each letter's Morse equivalent is inscribed.
char *morse_code[] = {
    ".-",    // A
    "-...",  // B
    "-.-.",  // C
    "-..",   // D
    ".",     // E
    "..-.",  // F
    "--.",   // G
    "....",  // H
    "..",    // I
    ".---",  // J
    "-.-",   // K
    ".-..",  // L
    "--",    // M
    "-.",    // N
    "---",   // O
    ".--.",  // P
    "--.-",  // Q
    ".-.",   // R
    "...",   // S
    "-",     // T
    "..-",   // U
    "...-",  // V
    ".--",   // W
    "-..-",  // X
    "-.--",  // Y
    "--.."   // Z
};

// A scribe to translate letters to their binary souls.
void to_morse(const char *text) {
    // The parchment to hold the mighty scroll of Morse symbols.
    char morse_output[1024] = ""; 

    // As we traverse the text, thus converting to Morse.
    for (int i = 0; text[i] != '\0'; i++) {
        char letter = text[i];

        // If the knight be a space, we etch a space in the morse scroll.
        if (letter == ' ') {
            strcat(morse_output, "  "); // Two spaces for discernment.
            continue;
        }

        // Ensure our noble letter is ’A’ to ’Z’.
        if (letter >= 'A' && letter <= 'Z') {
            strcat(morse_output, morse_code[letter - 'A']);
        } 
        // Or, for the fair maidens, 'a' to 'z'.
        else if (letter >= 'a' && letter <= 'z') {
            strcat(morse_output, morse_code[letter - 'a']);
        }
        
        strcat(morse_output, " "); // Space for each letter's Morse counterpart.
    }

    // A flood of Morse hath emerged!
    printf("The sacred Morse translation is:\n%s\n", morse_output);
}

// The herald who hands the squire an invocation.
int main() {
    char message[256];

    // The grand introduction to our task.
    printf("Harken, brave soul, enter thy text for Morse translation:\n");
    fgets(message, sizeof(message), stdin);

    // Strip the trailing newline, a curse placed by the parchment.
    message[strcspn(message, "\n")] = 0;

    // With valiant hearts, deliver the text to the scribe.
    to_morse(message);
    
    // The end of our quest has come.
    return 0;
}