//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80         // Width of the ASCII art
#define HEIGHT 20        // Height of the ASCII art

void print_border() {
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");
}

void print_banner() {
    printf("#");
    printf("       Medieval ASCII Art Generator      ");
    printf("#\n");
}

void generate_ascii_art(const char* text) {
    int len = strlen(text);
    int start_pos = (WIDTH - len) / 2;

    for (int i = 1; i < HEIGHT - 1; i++) {
        printf("#");
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT / 2 && j >= start_pos && j < start_pos + len) {
                putchar(text[j - start_pos]);
            } else {
                putchar(' ');
            }
        }
        printf("#\n");
    }
}

int main() {
    char text[100];
    
    // Setting some enchanting phrases
    printf("Hark! Enter yon text for thy ASCII art: ");
    fgets(text, sizeof(text), stdin);
    
    // Remove newline character from fgets
    text[strcspn(text, "\n")] = 0;

    // Printing the ASCII art
    print_border();
    print_banner();
    print_border();
    generate_ascii_art(text);
    print_border();

    printf("\nMay thy day be filled with valiant quests and noble deeds!\n");
    return 0;
}