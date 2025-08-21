//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: curious
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1000

// Function to translate a character to alien language
char translateChar(char c) {
    // Simple character translation map
    switch (c) {
        case 'a': return 'α'; // alpha
        case 'b': return 'β'; // beta
        case 'c': return 'Γ'; // gamma
        case 'd': return 'Δ'; // delta
        case 'e': return 'ε'; // epsilon
        case 'f': return 'ϕ'; // phi
        case 'g': return 'Γ'; // gamma
        case 'h': return 'η'; // eta
        case 'i': return 'ι'; // iota
        case 'j': return 'ϳ'; // yods
        case 'k': return 'κ'; // kappa
        case 'l': return 'λ'; // lambda
        case 'm': return 'μ'; // mu
        case 'n': return 'ν'; // nu
        case 'o': return 'ω'; // omega
        case 'p': return 'π'; // pi
        case 'q': return 'Q'; // just for the sake of it
        case 'r': return 'ρ'; // rho
        case 's': return 'ς'; // sigma (final)
        case 't': return 'τ'; // tau
        case 'u': return 'υ'; // upsilon
        case 'v': return 'ν'; // just a quirky twist
        case 'w': return 'ω'; // omega again
        case 'x': return 'ξ'; // xi
        case 'y': return 'ψ'; // psi
        case 'z': return 'ζ'; // zeta
        default: return c; // represent spaces and other characters faithfully
    }
}

// Fun function to translate a string into alien language
void translateToAlien(const char *input, char *output) {
    int len = strlen(input);
    for (int i = 0; i < len; i++) {
        output[i] = translateChar(tolower(input[i]));
    }
    output[len] = '\0'; // Null-terminate the output string
}

int main() {
    char input[MAX_LEN];
    char output[MAX_LEN];

    printf("Welcome to the Alien Language Translator! 🛸\n");
    printf("Enter a phrase in English (max 999 characters):\n");
    
    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Error reading input. Exiting...\n");
        return 1;
    }

    // Remove newline character from the input if it exists
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    translateToAlien(input, output);
    
    printf("Translated to Alien Language: %s\n", output);
    printf("May the stars align in your favor! 🌌\n");

    return 0;
}