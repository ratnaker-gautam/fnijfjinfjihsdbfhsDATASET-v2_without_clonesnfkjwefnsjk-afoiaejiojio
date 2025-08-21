//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: romantic
// In this gentle embrace of code, let's embark on a love story, where user input's purity shall be preserved.

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Defining our sentinel, the guardian of hearts (input)
#define MAX_INPUT_SIZE 1024

// Our main suitor, the sanitizer, ready to refine every word
char* sanitizeInput(char* input, int maxLength) {
    // Trim leading and trailing spaces, unveiling the input's true intentions
    while (isspace(*input)) input++;
    size_t inputLength = strlen(input);
    while (inputLength > 0 && isspace(input[inputLength - 1])) inputLength--;
    input[inputLength] = '\0';  // Sealing the trimmed input with a gentle kiss

    // Allocating a new abode for the sanitized input, filled with passion and precision
    char* sanitizedInput = (char*)malloc(maxLength);
    if (sanitizedInput == NULL) {  // Handling memory's whims with grace
        printf("Alas, my heart breaks. Memory's embrace eludes us.\n");
        return NULL;
    }

    // A gentle caress, removing special characters, like thorns from a rose
    int sanitizedInputLength = 0;
    for (int i = 0; i < inputLength; i++) {
        if (isalnum(input[i]) || input[i] == ' ') {
            sanitizedInput[sanitizedInputLength++] = input[i];
        }
    }
    sanitizedInput[sanitizedInputLength] = '\0';  // Sealing the sanitized input with a final kiss

    // Returning the sanitized input, pure and ready to enchant
    return sanitizedInput;
}

int main() {
    // A warm greeting, inviting the user to share their unblemished thoughts
    printf("My dearest, let your heart's desires flow into my ears.\nEnter your message (less than %d characters, please):\n", MAX_INPUT_SIZE - 1);

    // Awaiting the user's poetic whispers
    char input[MAX_INPUT_SIZE];
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Invoking our sanitizer, a beacon of precision amidst the chaos of input
    char* sanitizedInput = sanitizeInput(input, MAX_INPUT_SIZE);
    if (sanitizedInput == NULL) {  // Handling memory's whims with grace
        printf("Alas, our rendezvous is cut short. Memory's embrace eludes us.\n");
        return EXIT_FAILURE;
    }

    // Basking in the sanitized input's radiance, free from impurities
    printf("\nYour message, adorned with purity and grace:\n%s\n", sanitizedInput);

    // Farewell, my love, until the next exchange of words
    printf("Until the stars align again, my heart shall cherish the essence of your sanitized words.\nFarewell, my love.\n");

    // Releasing the sanitizedInput's embrace, letting the memory flow back to the celestial void
    free(sanitizedInput);

    return EXIT_SUCCESS;
}