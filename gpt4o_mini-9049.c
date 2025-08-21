//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// AHAHA! What's that?! An alien language translator?! Let's go!
void translateToAlien(char *input, char *output) {
    int i, outputIndex = 0;
    char vowels[] = "aeiou";
    // YIKES! Prepare to be amazed!

    for (i = 0; input[i] != '\0'; i++) {
        char ch = tolower(input[i]); // Let's lower the case; aliens dig that!

        // NOW, let's check if it's a vowel...
        if (strchr(vowels, ch)) {
            // Surprise! Move to the next vowel!
            switch (ch) {
                case 'a': output[outputIndex++] = 'e'; break;
                case 'e': output[outputIndex++] = 'i'; break;
                case 'i': output[outputIndex++] = 'o'; break;
                case 'o': output[outputIndex++] = 'u'; break;
                case 'u': output[outputIndex++] = 'a'; break;
            }
        } else {
            output[outputIndex++] = ch; // Just copy it over; easy peasy!
        }

        // OH WOW, now we append "zog" to every word!
        if (ch == ' ' || input[i + 1] == '\0') {
            // Make sure to adjust for the null terminator
            if (input[i + 1] == '\0') {
                // If we are at the end, append until we fill the space
                output[outputIndex++] = 'z';
                output[outputIndex++] = 'o';
                output[outputIndex++] = 'g';
            }
            output[outputIndex++] = 'z';
            output[outputIndex++] = 'o';
            output[outputIndex++] = 'g';
        }
    }
    output[outputIndex] = '\0'; // END string with a null character, woohoo!
}

int main() {
    char input[MAX_LENGTH], output[MAX_LENGTH];
    printf("Greetings, Earthling! 🎉 Please enter a sentence to translate to Alien Language: \n");
    
    // UH OH! Let's get input carefully!
    if (fgets(input, MAX_LENGTH, stdin) == NULL) {
        printf("Oh no! I couldn't read your input! 😱\n");
        return 1;
    }

    // Removing the newline character if present
    input[strcspn(input, "\n")] = 0; 

    // ALRIGHT! Time to translate!
    translateToAlien(input, output);

    // TA DA! Presenting the translated alien text!
    printf("Your Alien Language translation is: %s\n", output);
    
    // Aaaaaaand, just like that, we are done! 
    return 0;
}