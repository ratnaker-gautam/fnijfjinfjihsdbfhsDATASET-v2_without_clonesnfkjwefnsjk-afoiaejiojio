//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25

void print_banner() {
    printf("-----------------------------------------------------\n");
    printf("          Welcome to the ASCII Art Generator         \n");
    printf("-----------------------------------------------------\n");
}

void print_ascii_art(char *text) {
    int i, j;
    char ascii_art[10][MAX_WIDTH] = {
        {"  ## ##   ######   ##    ##   ######   ######   #######"},
        {" ##   ##  ##    ##  ##  ##   ##    ## ##    ## ##     ##"},
        {" ##        ##       ####     ##        ##        ##     ##"},
        {" ##   ##   ##       ##  ##   ##   ###  ##       ##     ##"},
        {"  ## ##    ######   ##    ##   ######   ######   #######"}
    };

    printf("\nASCII Art Representation:\n");
    for (j = 0; j < MAX_HEIGHT; j++) {
        for (i = 0; i < strlen(text); i++) {
            // Limit the text to the size of ascii_art
            if (i < 10) {
                printf("%s ", ascii_art[j % 5]);
            }
        }
        printf("\n");
    }
}

void convert_to_ascii(char *text) {
    printf("\nConverting '%s' to ASCII Art...\n", text);
    print_ascii_art(text);
}

int main() {
    char input[MAX_WIDTH];

    print_banner();
    
    printf("Enter text to convert (max %d characters): ", MAX_WIDTH - 1);
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input if present
    input[strcspn(input, "\n")] = '\0';
    
    // Simplify to a single line of ASCII art
    convert_to_ascii(input);

    printf("\nThank you for using the ASCII Art Generator! Bye!\n");

    return 0;
}