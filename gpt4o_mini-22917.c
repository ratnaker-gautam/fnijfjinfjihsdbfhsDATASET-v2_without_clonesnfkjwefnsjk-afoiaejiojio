//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define ALIEN_STRING "👾🚀👽🔭👁️" // Some alien icons just to shock you!

// Function prototypes
void translateToAlien(const char *input, char *output);

int main() {
    char humanInput[BUFFER_SIZE];
    char alienOutput[BUFFER_SIZE];

    printf("🔊 Welcome Earthling! Prepare your words for TRANSLATION! 👽\n");
    printf("💬 Enter your human sentence (up to %d characters): \n", BUFFER_SIZE - 1);

    // Get user input
    if (fgets(humanInput, sizeof(humanInput), stdin) != NULL) {
        // Remove newline character, if present
        humanInput[strcspn(humanInput, "\n")] = '\0';
        
        // Alert the user on processing
        printf("🚀 Processing your message into the alien tongue... 🤖\n");

        // Translate to alien language
        translateToAlien(humanInput, alienOutput);
        
        // Output the alien translation with a twist
        printf("👽 Here is your message in ALIEN speak: %s %s\n", alienOutput, ALIEN_STRING);
    } else {
        printf("🛑 Error reading input! Check your earthling technology! ⚠️\n");
    }

    return 0;
}

void translateToAlien(const char *input, char *output) {
    // Available character mapping
    const char *humanChars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz ";
    const char *alienChars = "👾👽🔥🌌✨🐉🙉🛸🌠👁️⚙️🪐🦑🐙🌎👻👺😱🤖";
    
    int inputLength = strlen(input);
    output[0] = '\0'; // Initialize output string

    // Shock and awe translation process
    for (int i = 0; i < inputLength; ++i) {
        char *charPos = strchr(humanChars, input[i]);
        if (charPos) {
            int index = charPos - humanChars; // Find index
            // Mysteriously convert to alien character
            strncat(output, &alienChars[index], 1);
        } else {
            // Unknown character, keep it as is
            strncat(output, &input[i], 1);
        }
    }
    
    // Adding a shocking twist - the alien language makes no sense!
    strcat(output, " 💫⚡💢🌌");
}