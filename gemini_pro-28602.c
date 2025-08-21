//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: creative
// **Alien Language Translator**

// **Objectives:**
// - Decode a secret Alien message.
// - Translate the decoded message into English.

// **Intergalactic Communication Lexicon:**

#include <stdio.h>
#include <string.h>

// **Galactic Codebook:**
const char *alienToEnglish[] = {
    "Alpha", "Bravo", "Charlie", "Delta", "Echo",
    "Foxtrot", "Golf", "Hotel", "India", "Juliet",
    "Kilo", "Lima", "Mike", "November", "Oscar",
    "Papa", "Quebec", "Romeo", "Sierra", "Tango",
    "Uniform", "Victor", "Whiskey", "X-ray", "Yankee",
    "Zulu", "Period", "Comma", "Exclamation", "Question",
    "Space"
};

// **Decoding Function:**
char *decodeAlien(char *alienMessage) {
    int len = strlen(alienMessage);
    char *decodedMessage = malloc(len + 1);
    
    for (int i = 0; i < len; i++) {
        char c = alienMessage[i];
        int index = c - 'A';
        if (index >= 0 && index < 32) {
            strcpy(decodedMessage + i, alienToEnglish[index]);
        } else {
            decodedMessage[i] = c;
        }
    }
    decodedMessage[len] = '\0'; // Null-terminate the string
    
    return decodedMessage;
}

// **Translation Function:**
char *translateEnglish(char *decodedMessage) {
    char *translatedMessage = malloc(strlen(decodedMessage) + 1);
    int i, j = 0;
    
    for (i = 0; decodedMessage[i] != '\0'; i++) {
        if (decodedMessage[i] == ' ') {
            translatedMessage[j++] = ' ';
        } else if (decodedMessage[i] == '.' || decodedMessage[i] == ',') {
            translatedMessage[j++] = decodedMessage[i];
        } else {
            int len = strlen(decodedMessage + i);
            for (int k = 0; k < 32; k++) {
                if (!strcmp(decodedMessage + i, alienToEnglish[k])) {
                    translatedMessage[j++] = k + 'a';
                    i += len - 1;
                    break;
                }
            }
        }
    }
    translatedMessage[j] = '\0'; // Null-terminate the string
    
    return translatedMessage;
}

// **Intergalactic Terminal:**
int main() {
    
    // Receive the Alien message:
    char alienMessage[] = "Bravo Foxtrot Tango Alpha Sierra Echo November";
    
    // Decode the message:
    char *decodedMessage = decodeAlien(alienMessage);
    printf("Decoded Message: %s\n", decodedMessage);
    
    // Translate the message:
    char *translatedMessage = translateEnglish(decodedMessage);
    printf("Translated Message: %s\n", translatedMessage);
    
    // Galactic Greetings:
    printf("\nGreetings from Earth, Alien! Your message has been successfully decoded and translated.\n");
    
    // Liberation from Code-Speak:
    free(decodedMessage);
    free(translatedMessage);
    
    return 0;
}