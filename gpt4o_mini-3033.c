//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

// A tragic tale of love transcribed into the code of Morse, 
// where all letters and numbers must sing their sounds,
// thus revealing their secrets in dots and dashes.

void morse_code(char ch) {
    switch (ch) {
        case 'A': printf(".- "); break;
        case 'B': printf("-... "); break;
        case 'C': printf("-.-. "); break;
        case 'D': printf("-.. "); break;
        case 'E': printf(". "); break;
        case 'F': printf("..-. "); break;
        case 'G': printf("--. "); break;
        case 'H': printf(".... "); break;
        case 'I': printf(".. "); break;
        case 'J': printf(".--- "); break;
        case 'K': printf("-.- "); break;
        case 'L': printf(".-.. "); break;
        case 'M': printf("-- "); break;
        case 'N': printf("-. "); break;
        case 'O': printf("--- "); break;
        case 'P': printf(".--. "); break;
        case 'Q': printf("--.- "); break;
        case 'R': printf(".-. "); break;
        case 'S': printf("... "); break;
        case 'T': printf("- "); break;
        case 'U': printf("..- "); break;
        case 'V': printf("...- "); break;
        case 'W': printf(".-- "); break;
        case 'X': printf("-..- "); break;
        case 'Y': printf("-.-- "); break;
        case 'Z': printf("--.. "); break;
        case '0': printf("----- "); break;
        case '1': printf(".---- "); break;
        case '2': printf("..--- "); break;
        case '3': printf("...-- "); break;
        case '4': printf("....- "); break;
        case '5': printf("..... "); break;
        case '6': printf("-.... "); break;
        case '7': printf("--... "); break;
        case '8': printf("---.. "); break;
        case '9': printf("----. "); break;
        case ' ': printf("/ "); break; // space in Morse code
        default: printf("? "); // unknown character
    }
}

// A sweet soliloquy of conversion beginnings,
void act_one() {
    printf("Oh, fair Romeo, what dost thou speak?\n");
    printf("To convert our words into a silent realm,\n");
    printf("Let each character dance upon this screen,\n");
}

// Act two, where the heart is spoken through code.
void act_two() {
    char message[256]; // Our whispered private dialogue.
    printf("Enter thy sweet words, dear Juliet: ");
    fgets(message, sizeof(message), stdin); // Receive the heartfelt message.
    
    printf("\nIn the name of love, thy words in Morse:\n");
    
    // As the clock strikes, each character shall be cast.
    for (int i = 0; message[i] != '\0'; i++) {
        morse_code(toupper(message[i])); // Convert each letter to Morse, reveling in love's embrace.
    }
    
    printf("\n\nThus, the tale unfolds in a form unseen,\n");
}

// The final act, where all shall conclude.
void act_three() {
    printf("\nAlas, even in silence, love prevails,\n");
    printf("For in each dot and dash, thy heart shall echo,\n");
    printf("Forever entwined in a dance of light and dark,\n");
    printf("Written in the stars as we depart.\n");
}

int main() {
    act_one();
    act_two();
    act_three();
    return 0;
}