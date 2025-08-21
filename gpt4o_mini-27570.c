//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A play unfolds as we convert colors bright,
// From hex to RGB, and back to the light.
// Dear Montague and Capulet, let us begin,
// To see if this rivalry shall end in a win.

void hexToRGB(const char *hex, int *r, int *g, int *b) {
    // Fair colors await, in a hex code so fine,
    // Let's split the string, and let them align.
    sscanf(hex, "#%2x%2x%2x", r, g, b);
}

void rgbToHex(int r, int g, int b, char *hex) {
    // Construct we must, a hex code anew,
    // From RGB values, a hex we will brew.
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

int main() {
    char choice;
    char hex[8];
    int r, g, b;

    // Enter the stage, a choice to be made,
    // 'H' for hex, 'R' for RGB – let the characters cascade.
    printf("In yonder realm of colors bright,\n");
    printf("Do thou wish to convert (H)ex to (R)GB, or (R)GB to (H)ex? (H/R): ");
    scanf(" %c", &choice);

    // A choice of paths, to either side we tread,
    if (choice == 'H' || choice == 'h') {
        // To RGB we venture, from hex's sweet start,
        printf("Enter a hex color code (e.g., #FF5733): ");
        scanf("%s", hex);
        // Colors are extracted, like secrets untold,
        hexToRGB(hex, &r, &g, &b);
        printf("Ah, the radiant colors, as told by the fates:\n");
        printf("R: %d, G: %d, B: %d\n", r, g, b);
    }
    else if (choice == 'R' || choice == 'r') {
        // Towards hex we venture, from RGB's embrace,
        printf("Enter the values of R, G, and B, in this place:\n");
        printf("R: ");
        scanf("%d", &r);
        printf("G: ");
        scanf("%d", &g);
        printf("B: ");
        scanf("%d", &b);
        // A hex code we craft, with love and with care,
        char hex[8];
        rgbToHex(r, g, b, hex);
        printf("Behold the hex code, a radiance rare:\n");
        printf("Hex: %s\n", hex);
    }
    else {
        // A choice so vexed, like love's fickle hand,
        printf("Alas, dear friend, your choice is unplanned.\n");
    }
    // As the curtain falls on this tale of light,
    printf("Thanks for joining, in this colorful plight!\n");

    return 0; // Exit the stage of life's brief show,
}