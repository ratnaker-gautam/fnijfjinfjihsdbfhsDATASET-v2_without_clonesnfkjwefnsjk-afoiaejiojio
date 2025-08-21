//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: immersive
// Behold, the masterpiece, C Pattern Printing!

#include <stdio.h>
#include <ctype.h>

// Pallet of characters for our canvas
char dark[] = "\033[1;37m";
char light[] = "\033[1;32m";
char bright[] = "\033[1;33m";
char inverse[] = "\033[7m";
char reset[] = "\033[0m";

// Our brush, the mighty loop, paints the canvas
int main() {
    int i, j, k, l, m, n;

    // Dimensional canvas
    for (i = 0; i < 3; i++) {
        // Choose our dark hue
        if (i == 0)
            printf("%s", dark);
        else if (i == 1)
            printf("%s", inverse);
        else
            printf("%s", light);

        // Draw rows and columns
        for (j = 0; j < 3; j++) {
            // Toggle between light and dark shades
            if ((j + i) % 2 == 0)
                printf("%s  ", bright);
            else
                printf("%s  ", reset);

            for (k = 0; k < 4; k++) {
                // Create the diamond pattern
                if (k < j)
                    printf(" ");
                else if (k == j)
                    printf("'");
                else
                    printf("o");
            }
        }

        // Line break for next row
        printf("\n");
    }

    // Draw the pyramid
    for (l = 0; l < 2; l++) {
        // Choose our light hue
        if (l == 0)
            printf("%s", light);
        else
            printf("%s", bright);

        // Build the base of the pyramid
        for (m = 0; m < 3; m++) {
            if (m == 0)
                printf("   ");
            else if (m == 1)
                printf("  ");
            else
                printf(" ");
        }

        // Print the first line of the pyramid
        printf("^");

        // Print the stairs of the pyramid
        for (n = 0; n < 3; n++) {
            printf("  ");
            if (n > 0)
                printf("^");
        }

        // Line break for next row
        printf("\n");
    }

    return 0;
}