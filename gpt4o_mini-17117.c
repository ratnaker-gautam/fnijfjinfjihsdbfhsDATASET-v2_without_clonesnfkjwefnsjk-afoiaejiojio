//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_COLOR_INPUT 20

typedef struct {
    char name[50];
    char favoriteColor[MAX_COLOR_INPUT];
} Player;

void convertToRGB(char *color, int *r, int *g, int *b) {
    if (color[0] == '#') {
        // HEX format
        sscanf(color + 1, "%02x%02x%02x", r, g, b);
    } else if (sscanf(color, "rgb(%d,%d,%d)", r, g, b) == 3) {
        // RGB format
    } else {
        // Named color conversion
        if (strcmp(color, "red") == 0) {
            *r = 255; *g = 0; *b = 0;
        } else if (strcmp(color, "green") == 0) {
            *r = 0; *g = 255; *b = 0;
        } else if (strcmp(color, "blue") == 0) {
            *r = 0; *g = 0; *b = 255;
        } else {
            *r = *g = *b = 0; // Default for unknown colors
        }
    }
}

void convertToHEX(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

void displayColorConversion(Player player) {
    int r, g, b;
    char hex[8];

    convertToRGB(player.favoriteColor, &r, &g, &b);
    convertToHEX(r, g, b, hex);

    printf("\n%s's favorite color in different formats:\n", player.name);
    printf("Input Color: %s\n", player.favoriteColor);
    printf("RGB: rgb(%d,%d,%d)\n", r, g, b);
    printf("HEX: %s\n\n", hex);
}

int main() {
    Player players[MAX_PLAYERS];
    int count = 0;
    char choice;

    printf("Welcome to the Multiplayer Color Code Converter!\n");

    do {
        if (count >= MAX_PLAYERS) {
            printf("Maximum number of players reached!\n");
            break;
        }

        printf("Enter player's name: ");
        scanf("%s", players[count].name);
        printf("Enter favorite color (HEX, RGB or name): ");
        scanf("%s", players[count].favoriteColor);

        displayColorConversion(players[count]);
        count++;

        printf("Would you like to add another player? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');

    printf("Thanks for playing! Here are all the entered colors:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %s\n", players[i].name, players[i].favoriteColor);
    }

    return 0;
}