//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

#define MAX_INPUT 256

void print_art(const char *text) {
    for(int i = 0; i < strlen(text); i++) {
        char ch = text[i];
        if(ch == ' ') {
            printf("   "); // Space
        } else if(ch >= 'A' && ch <= 'Z') {
            printf("  %c  ", ch);
        } else if(ch >= 'a' && ch <= 'z') {
            printf("  %c  ", ch);
        } else if(ch == '.') {
            printf("  *  "); // Dot represented by *
        } else if(ch == ',') {
            printf("  .  "); // Comma represented by .
        } else {
            printf("  ?  "); // Unknown character
        }
    }
    printf("\n");
}

void intro() {
    printf("In fair Verona, where we set our scene,\n");
    printf("A tale of love and tragedy unseen.\n");
    printf("Bring forth thy text, so sweet and fair,\n");
    printf("I'll weave it in art with utmost care.\n\n");
}

int main() {
    char input[MAX_INPUT];

    intro();
    
    printf("Enter a line of text to transform into ASCII art: \n");
    fgets(input, sizeof(input), stdin);

    // Remove the newline character from input
    input[strcspn(input, "\n")] = 0;

    printf("\nAs thou wishest, thy words transformed:\n");
    print_art(input);

    printf("\nThus ends our tale, a simple craft,\n");
    printf("May words of love always make hearts laugh.\n");
    
    return 0;
}