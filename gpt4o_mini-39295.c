//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 30

void print_character(char c, int count) {
    for (int i = 0; i < count; i++) {
        putchar(c);
    }
}

void generate_ascii_art(const char *text) {
    int length = strlen(text);
    if (length == 0) {
        printf("The void is empty, a clear canvas awaits.\n");
        return;
    }
    
    int center_offset = (WIDTH - length) / 2;
    int wave = 0;

    // Surrealist approach: Characters dancing in waves
    for (int y = 0; y < HEIGHT; y++) {
        int pattern_offset = (wave % 5) - 2; // Create a wave effect
        for (int x = 0; x < WIDTH; x++) {
            if (x == center_offset + pattern_offset) {
                putchar(text[y % length]); // Loop through text for y position
            } else if (x == (WIDTH - center_offset) - pattern_offset - 1) {
                putchar(text[length - 1 - (y % length)]); // Mirror text
            } else {
                putchar(' '); // Fill the gaps with spaces
            }
        }
        putchar('\n');
        wave++; // Move to the next wave
    }
}

void draw_frame(int height) {
    print_character('~', WIDTH);
    for (int i = 0; i < height; i++) {
        putchar('~');
        print_character(' ', WIDTH - 2);
        putchar('~');
        putchar('\n');
    }
    print_character('~', WIDTH);
}

int main() {
    char input[256];

    printf("Welcome to the Surrealist ASCII Art Generator!\n");
    printf("Enter the text you wish to transform into art, or 'exit' to leave: \n");
    
    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            printf("The journey ends here, all is but a dream...\n");
            break;
        }
        
        printf("\n");
        draw_frame(HEIGHT); // Draw frame first
        generate_ascii_art(input);
        printf("\n");
    }
    
    return 0;
}