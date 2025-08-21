//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

void displayMessage() {
    printf("In fair Verona, where we lay our scene,\n");
    printf("A tale of love, and death, and fate so keen.\n");
    printf("Lo! This program, for you, doth I create,\n");
    printf("To turn thy words into Morse, a twisted plate.\n\n");
}

void showInstructions() {
    printf("Enter text to be transformed into Morse Code: \n");
    printf("Where 'A' is .- and 'B' is -... so let it be with thee,\n");
    printf("For every letter a sound shall there be,\n");
}

void toMorse(const char *input) {
    const char *morseCode[] = {
        ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-",
        ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-",
        ".--", "-..-", "-.--", "--..", "/", " " // space for separation
    };

    char inputUpper[100];
    strcpy(inputUpper, input);
    for(int i = 0; inputUpper[i]; i++){
        inputUpper[i] = toupper(inputUpper[i]);
    }

    printf("Alas! The Morse Code doth appear thusly:\n");
    for (int i = 0; inputUpper[i] != '\0'; i++) {
        if (inputUpper[i] >= 'A' && inputUpper[i] <= 'Z') {
            printf("%s ", morseCode[inputUpper[i] - 'A']);
        } else if (inputUpper[i] == ' ') {
            printf("%s ", morseCode[26]); // for space
        } else {
            printf("? "); // unknown characters become a question mark
        }
    }
    printf("\n");
}

int main() {
    displayMessage();
    showInstructions();

    char input[100];
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    toMorse(input);

    printf("Thus ends our tale of conversion bright,\n");
    printf("With letters and symbols danced through the night.");
    
    return 0;
}