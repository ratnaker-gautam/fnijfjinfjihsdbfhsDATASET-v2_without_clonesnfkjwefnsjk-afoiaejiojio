//Falcon2-11B DATASET v1.0 Category: Text to ASCII art generator ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <unistd.h>

int main() {
    srand(time(NULL)); // initialize random number generator
    char* input = "Hello, world!"; // input string to convert to ASCII art
    int width = 80; // width of output ASCII art
    int height = 24; // height of output ASCII art
    int max_length = strlen(input) * 2; // maximum length of each line in ASCII art
    int i, j;

    printf("  ___           _                            ___           _     \n");
    printf(" |_ _| __ _  ___| | __ _ _ __ ___   ___ _ __  |_ _| __ _  ___| |__   \n");
    printf("  | || '__|| / __| |/ _` | '_ ` _ \\ / _ \\ '_ \\  | || '__|| / __| '_ \\  \n");
    printf(" | || |  | \\__ \\ | (_| | | | | | |  __/ | | | | || |  | \\__ \\ | | |  \n");
    printf(" |___|_|   |___/ | \\__,_|_| |_| |_|\\___|_| |_| |___|_|  |___/_| |_|  \n");
    printf("                                                                                    \n");
    printf("                             A Linus Torvalds ASCII art generator by @jlopezroo\n");

    for (i = 0; i < max_length; i++) {
        for (j = 0; j < height; j++) {
            int x = rand() % (width - 1); // random position for character on line
            int y = rand() % (height - 1); // random position for character on line
            int c = (int)input[i*2] | (int)input[i*2+1] << 8; // get ASCII code for character

            if (c > 31 && c < 127) { // check if character is printable
                if (c == 32 || c == 33 || c == 126) { // newline or tab
                    printf("\n");
                } else if (c == 10) { // newline
                    printf("\n");
                } else {
                    printf("%c", c); // print character
                }
            } else {
                printf(" "); // print space if character is not printable
            }

            if (y == height - 1) { // end of line
                printf("\n");
            } else {
                printf(" "); // print space between lines
            }
        }
        printf("\n");
    }

    return 0;
}