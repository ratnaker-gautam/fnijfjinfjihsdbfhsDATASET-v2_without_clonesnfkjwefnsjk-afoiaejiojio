//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

void show_intro() {
    printf("In the land where colors whisper and shadows play,\n");
    printf("We channel the abstract thoughts through a prism of code.\n");
    printf("Welcome to the Surrealist Color Code Converter!\n");
    printf("Here, the RGB transforms into dazzling hex and vice versa.\n");
    printf("Let your imagination flow, and let’s begin!\n\n");
}

void to_hex(int r, int g, int b) {
    char hex[7];
    sprintf(hex, "#%02X%02X%02X", r, g, b);
    printf("The vibrant RGB(%d, %d, %d) illuminates as the ethereal HEX: %s\n", r, g, b, hex);
}

void to_rgb(const char *hex) {
    int r, g, b;
    sscanf(hex + 1, "%02X%02X%02X", &r, &g, &b);
    printf("The mystic HEX: %s morphs into RGB(%d, %d, %d)\n", hex, r, g, b);
}

void user_input() {
    char choice[10];
    
    printf("Choose your path (type 'rgb' for RGB to HEX or 'hex' for HEX to RGB): ");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0;  // Remove newline character
    
    if (strcmp(choice, "rgb") == 0) {
        int r, g, b;
        printf("Enlighten me with your R, G, B values (0-255): ");
        scanf("%d %d %d", &r, &g, &b);
        to_hex(r, g, b);
    } else if (strcmp(choice, "hex") == 0) {
        char hex[8];
        printf("Input the glowing HEX code (like #FF5733): ");
        scanf("%s", hex);
        to_rgb(hex);
    } else {
        printf("Ah, the paths of choice can be bewildering! Enter either 'rgb' or 'hex'.\n");
    }
}

void fight_with_error_message() {
    printf("If darkness strikes with errors,\n");
    printf("Remember to wield the sword of correctness:\n");
    printf("- RGB values must whisper numbers from 0 to 255.\n");
    printf("- The HEX must be adorned with a '#' followed by six luminous characters.\n\n");
}

void ask_for_replay() {
    char reply[10];
    printf("Do you dare to continue this colorful journey? (yes/no): ");
    fgets(reply, sizeof(reply), stdin);
    reply[strcspn(reply, "\n")] = 0;  // Remove newline character
    
    if (strcmp(reply, "yes") == 0) {
        user_input();
    } else if (strcmp(reply, "no") == 0) {
        printf("Farewell, brave traveler! May colors always guide your dreams.\n");
    } else {
        printf("Your answer escapes the bounds of reality! Please reply with ‘yes’ or ‘no’.\n");
        ask_for_replay();
    }
}

int main() {
    show_intro();
    
    while (1) {
        user_input();
        fight_with_error_message();
        ask_for_replay();
    }
    
    return 0;
}