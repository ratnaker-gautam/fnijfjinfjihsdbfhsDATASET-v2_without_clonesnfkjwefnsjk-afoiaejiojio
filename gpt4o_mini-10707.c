//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

// A tragic declaration of love, encoded in the whispers of Morse.
const char *morse_code[] = {
    ".-",    "-...",  "-.-.",  "-..",   ".",     "..-.",  "--.",   "....",  
    "..",    ".---",  "-.-",   ".-..",  "--",    "-.",    "---",   ".--.",  
    "--.-",  ".-.",   "...",   "-",     "..-",   "...-",   ".--",   "-..-",  
    "-.--",  "--..",  " "      // Space as a woe between letters.
};

const char *letters[] = {
    "A", "B", "C", "D", "E", "F", "G", "H", 
    "I", "J", "K", "L", "M", "N", "O", "P", 
    "Q", "R", "S", "T", "U", "V", "W", "X", 
    "Y", "Z", " " // Ensure to capture our eternal pause.
};

// A heart that beats in Morse; the length of the loving expression.
void text_to_morse(const char *input) {
    printf("In the realm of shadows and light, hear my declaration:\n");

    for (int i = 0; input[i] != '\0'; i++) {
        char ch = toupper(input[i]);
        int found = 0;
        
        // A search for the letter amidst the stars of fate.
        for (int j = 0; j < 26; j++) {
            if (ch == *letters[j]) {
                printf("%s ", morse_code[j]);
                found = 1;
                break;
            }
        }
        
        // If our hero be but a space, let it echo softly.
        if (!found) {
            if (ch == ' ') {
                printf("   "); // Three spaces for a moment of heartache.
            }
        }
    }
    printf("\nFate hath sealed this heart's desire - in Morse, I have spoken.\n");
}

int main() {
    char input[100]; // A vessel to hold the dreams of two star-crossed lovers.

    printf("Enter your heartfelt message, dear user: ");
    fgets(input, sizeof(input), stdin);
    
    // Removing the newline that interrupts our flow.
    input[strcspn(input, "\n")] = 0;

    // A declaration of love rendered in the language of the stars.
    text_to_morse(input);

    return 0;
}