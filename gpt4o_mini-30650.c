//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256
#define ASCII_HEIGHT 6

const char *ascii_chars[ASCII_HEIGHT][95] = {
    {
        "  ##   ", "  # #  ", " ## ## ", " ##### ", " #   # ", " #   # ", " #   # ",
        " # # # ", "   #   ", " # # # ", "  # #  ", " ######", "    #  ", " #   # ", " ##    ",
        " ## ## ", " ## ## ", " ## ## ", "  # #  ", " ##### ", "      #", "      # ",
        " #     ", " #     ", " # # # ", " ###   ", "     # ", " #   # ", "     # ",
        " ##    ", "   #   ", "  ##   ", "   #   ", " #     ", "    #  ", " #     ",
    },
    {
        " #     ", " # #   ", "  # #  ", "     # ", "  #### ", "    #  ", " # # # ",
        " # # # ", " ##### ", "      #", " # #   ", " #   # ", "      #", "  ##   ", " # #   ",
        " # # ##", "    #  ", "  ## # ", " #     ", " ##### ", "      #", "     # ",
        "   ##  ", "  ###  ", " # # # ", "  # #  ", "  #    ", " #     ", "      # ",
        "    #  ", "  #   #", " ##  # ", "   ##  ", "  #    ", "  ##   ", "  #  ##",
    },
    {
        "  ##   ", " # #   ", " # #   ", " ##    ", " # ### ", "  # #  ", " #   # ",
        " ## ## ", " ##### ", "     # ", " #  ## ", " ##    ", " ## #  ", "  #  ##", "  #   ",
        " #  ## ", " # ##  ", "   ### ", " # ### ", "     # ", "       ", "       ",
        "    #  ", "  # #  ", "    #  ", "  #  # ", "  #    ", " ##    ", "  ##   ",
        "  ##   ", "  # #  ", "###    ", "   ##  ", "  # ## ", "      #", "       ",
    },
    {
        "  ##   ", "  # #  ", " ##### ", "   #   ", " ####   ", "  #### ", "  ##   ",
        "  #### ", "      #", "  # #  ", " ###   ", "      #", "      #", "  #  # ", " ###   ",
        "   #   ", " ## #  ", "      #", "  # #  ", "    ## ", "      #", "       ",
        "   ### ", " # ##  ", " ####  ", " #     ", "  # #  ", "  ###  ", "  ##   ",
        "  # #  ", "####   ", " ## #  ", "   ##  ", "   ##  ", "  ##   ", " #     ",
    },
    {
        " # #   ", "  ###  ", " #  ## ", "   #   ", "      #", " #  #  ", " #     ",
        "   #   ", " ###   ", "  ##   ", "      #", " # #   ", " ## #  ", " ## #  ", " #   # ",
        " ##  # ", " #     ", " ##    ", " ##    ", "   # # ", " ## #  ", "   ##  ",
        " ###   ", "   ### ", "  ###  ", " # ### ", " #   # ", " #     ", " ##  # ",
        "  ##   ", " ##   #", " # #   ", "###    ", "   ### ", "  ##   ", "      #",
    },
    {
        "#######", "#######", "#######", "#######", "#######", "#######", "###### ",
        " #     ", "  #  ##", " #     ", "  #    ", " ##    ", "  ##   ", "  #   ##",
        "  ###  ", "  #    ", " #  ###", "   ##  ", "  ## # ", "###### ", "  ##   ",
        "  #    ", "  ##   ", " #  ## ", " ######", "###    ", " #### ##", " ####   ",
        "    #  ", " ###  #", "  ##   ", " #  #  ", " ## ## ", "338### ", " # ##  ",
    }
};

// Function to convert character to ASCII art
void convertToASCIIArt(char *input) {
    int i, j, len = strlen(input);
    printf("\nASCII Art Representation:\n");
    for (i = 0; i < ASCII_HEIGHT; i++) {
        for (j = 0; j < len; j++) {
            if (input[j] >= ' ' && input[j] <= '~') {
                printf("%s", ascii_chars[i][(int)input[j] - ' ']);
            } else {
                printf("       ");
            }
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_INPUT];

    printf("Welcome to the C Text to ASCII Art Generator!\n");
    printf("Enter your text (max %d characters): ", MAX_INPUT - 1);
    if (fgets(input, MAX_INPUT, stdin) != NULL) {
        // Remove newline character if exists
        size_t length = strlen(input);
        if (length > 0 && input[length - 1] == '\n') {
            input[length - 1] = '\0';
        }
        convertToASCIIArt(input);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}