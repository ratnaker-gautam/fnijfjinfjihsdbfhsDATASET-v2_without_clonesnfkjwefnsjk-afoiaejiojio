//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEIGHT 10  
#define WIDTH 20  

char *textToASCII(char c) {
    switch(c) {
        case 'A': return "  A  ";
        case 'B': return "  B  ";
        case 'C': return "  C  ";
        case 'D': return "  D  ";
        case 'E': return "  E  ";
        case 'F': return "  F  ";
        case 'G': return "  G  ";
        case 'H': return "  H  ";
        case 'I': return "  I  ";
        case 'J': return "  J  ";
        case 'K': return "  K  ";
        case 'L': return "  L  ";
        case 'M': return "  M  ";
        case 'N': return "  N  ";
        case 'O': return "  O  ";
        case 'P': return "  P  ";
        case 'Q': return "  Q  ";
        case 'R': return "  R  ";
        case 'S': return "  S  ";
        case 'T': return "  T  ";
        case 'U': return "  U  ";
        case 'V': return "  V  ";
        case 'W': return "  W  ";
        case 'X': return "  X  ";
        case 'Y': return "  Y  ";
        case 'Z': return "  Z  ";
        case 'a': return "  a  ";
        case 'b': return "  b  ";
        case 'c': return "  c  ";
        case 'd': return "  d  ";
        case 'e': return "  e  ";
        case 'f': return "  f  ";
        case 'g': return "  g  ";
        case 'h': return "  h  ";
        case 'i': return "  i  ";
        case 'j': return "  j  ";
        case 'k': return "  k  ";
        case 'l': return "  l  ";
        case 'm': return "  m  ";
        case 'n': return "  n  ";
        case 'o': return "  o  ";
        case 'p': return "  p  ";
        case 'q': return "  q  ";
        case 'r': return "  r  ";
        case 's': return "  s  ";
        case 't': return "  t  ";
        case 'u': return "  u  ";
        case 'v': return "  v  ";
        case 'w': return "  w  ";
        case 'x': return "  x  ";
        case 'y': return "  y  ";
        case 'z': return "  z  ";
        case ' ': return "     ";
        default: return " ??? ";
    }
}

void printASCIIArt(const char *input) {
    if(input == NULL || strlen(input) == 0) {
        printf("Warning: You seem to have given me an empty string. I don't know what kind of ASCII art to create!\n");
        return;
    }

    for(int row = 0; row < HEIGHT; row++) {
        for(int i = 0; i < strlen(input); i++) {
            char *asciiSegment = textToASCII(input[i]);
            printf("%s ", asciiSegment);
        }
        printf("\n");
    }
}

void strictInputValidation(const char *input) {
    for(int i = 0; i < strlen(input); i++) {
        if(!(input[i] >= 'A' && input[i] <= 'Z') &&
           !(input[i] >= 'a' && input[i] <= 'z') &&
           !(input[i] == ' ')) {
            printf("Paranoid Warning: Unacceptable character detected: '%c'\n", input[i]);
            exit(EXIT_FAILURE);
        }
    }
}

int main(void) {
    char input[100];

    printf("Paranoid ASCII Art Generator v1.0\n");
    printf("Enter any string (only letters and spaces allowed): ");
    
    if(fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = '\0';
        strictInputValidation(input);
        printASCIIArt(input);
    } else {
        printf("IMPORTANT: Unable to read your input! The program will terminate.\n");
    }

    return 0;
}