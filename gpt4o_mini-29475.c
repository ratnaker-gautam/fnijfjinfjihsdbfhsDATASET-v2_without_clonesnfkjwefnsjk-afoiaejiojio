//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASCII_WIDTH 80
#define ASCII_HEIGHT 25

void print_ascii_char(char c) {
    // Simple ASCII art representation for each character
    switch (c) {
        case 'A':
            printf("   A   \n");
            printf("  A A  \n");
            printf(" AAAAA \n");
            printf("A     A\n");
            break;
        case 'B':
            printf("BBBBB  \n");
            printf("B    B \n");
            printf("BBBBB  \n");
            printf("B    B \n");
            printf("BBBBB  \n");
            break;
        case 'C':
            printf(" CCC   \n");
            printf("C   C  \n");
            printf("C      \n");
            printf("C   C  \n");
            printf(" CCC   \n");
            break;
        // Add more letters as needed
        case ' ':
            printf("\n\n\n\n\n");
            break;
        default:
            printf("Unknown character: %c\n", c);
            break;
    }
}

void print_ascii_text(const char* text) {
    for (int i = 0; i < strlen(text); i++) {
        print_ascii_char(text[i]);
    }
}

void clear_console() {
    // Clear the console using ANSI escape codes
    printf("\033[H\033[J");
}

void save_art_to_file(const char* text, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Could not open file for writing");
        return;
    }

    for (int i = 0; i < strlen(text); i++) {
        switch (text[i]) {
            case 'A':
                fprintf(file, "   A   \n  A A  \n AAAAA \nA     A\n");
                break;
            case 'B':
                fprintf(file, "BBBBB  \nB    B \nBBBBB  \nB    B \nBBBBB  \n");
                break;
            case 'C':
                fprintf(file, " CCC   \nC   C  \nC      \nC   C  \n CCC   \n");
                break;
            case ' ':
                fprintf(file, "\n\n\n\n\n");
                break;
            default:
                fprintf(file, "Unknown character: %c\n", text[i]);
                break;
        }
    }

    fclose(file);
    printf("ASCII art saved to %s\n", filename);
}

int main() {
    char input[100];
    char filename[100];
    
    clear_console();
    
    printf("Welcome to the ASCII Art Generator!\n");
    printf("Enter the text you want to convert to ASCII art: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character from the input
    input[strcspn(input, "\n")] = 0; 
    
    printf("Choose a filename to save the ASCII art (e.g., art.txt): ");
    fgets(filename, sizeof(filename), stdin);
    
    // Remove the newline character from the filename
    filename[strcspn(filename, "\n")] = 0; 

    printf("\nHere is your ASCII art:\n");
    print_ascii_text(input);

    save_art_to_file(input, filename);
    
    return 0;
}