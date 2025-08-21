//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>

void print_ascii_art(char *text) {
    const char *ascii_art[] = {
        "   ##    ##  ##    ##  ####  ##       ##  #####   ##      ###   ######",
        "   ##    ##  ###   ##   ##   ##       ##  ##   ##  ##     ## ##    ## ",
        "    ##   ##  ## ## ##   ##   ##       ##  ##   ##  ##     ## ##    ## ",
        "     ## ##   ##  ####   ##   ##       ##  #######   ##    ## ##    ## ",
        "      ###    ##   ###   ##   ##       ##  ##        ##   ## ##    ## ",
        "      ##     ##    ##   ##   ##       ##  ##         ## ##  ##    ## ",
        "     ##      ##    ##  ####   #######  ##  ##          ###   ######  ",
        " "
    };

    for (int i = 0; i < 7; i++) {
        printf("%s\n", ascii_art[i]);
    }
    
    printf("\nYour Text: %s\n\n", text);
    
    // Print the text in ASCII art with a little creativity
    for (int i = 0; i < strlen(text); i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            printf("  *  \n");
            printf(" * * \n");
            printf("*****\n");
            printf("*   *\n");
            printf("*   *\n");
            printf("\n");
        }
        else if (text[i] >= 'a' && text[i] <= 'z') {
            printf("  +  \n");
            printf(" + + \n");
            printf("+++++\n");
            printf("+   +\n");
            printf("+   +\n");
            printf("\n");
        }
        else if (text[i] == ' ') {
            printf("\n");
        } 
        else {
            printf("??\n\n");
        }
    }
}

int main() {
    char input_text[256];
    
    printf("Enter your text to convert to ASCII Art:\n");
    fgets(input_text, sizeof(input_text), stdin);
    
    // Remove newline character from input
    size_t len = strlen(input_text);
    if (len > 0 && input_text[len - 1] == '\n') {
        input_text[len - 1] = '\0';
    }
    
    print_ascii_art(input_text);
    
    return 0;
}