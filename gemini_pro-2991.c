//GEMINI-pro DATASET v1.0 Category: Binary Converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Ahoy, matey! Let's define a treasure chest to store our binary booty.
typedef struct BinaryTreasure {
    char *digits;
    int length;
} BinaryTreasure;

// Are you ready to embark on a grand quest, young adventurer?
int main(int argc, char **argv) {
    // Ah, the mighty integer we seek to plunder!
    long number;
    // Avast! We shall capture the number from the command line, if it be present.
    if (argc < 2) {
        printf("Yo ho ho! No number to convert? Shiver me timbers!\n");
        return 1;
    }
    number = strtol(argv[1], NULL, 10);

    // Tally ho! Prepare to transform the integer into its binary equivalent.
    printf("Prepare to witness the magic, young Bilbo! Behold, the binary booty:\n");
    BinaryTreasure treasure = { NULL, 0 };
    convert_to_binary(&treasure, number);

    // Ahoy, there! Let's display the treasure we've unearthed.
    printf("The binary digits of %ld, as you requested, me hearty:\n", number);
    for (int i = 0; i < treasure.length; i++) {
        printf("%c", treasure.digits[i]);
    }
    printf("\n");

    // Argh! Cast the treasure back to the depths from whence it came.
    free(treasure.digits);

    // Farewell, landlubber! May your coding adventures be filled with wind in your sails and binary treasures galore.
    return 0;
}

// Hoist the sails and set course for binary waters!
void convert_to_binary(BinaryTreasure *treasure, long number) {
    // Let's build a sturdy ship to sail the binary seas.
    treasure->digits = malloc(sizeof(char) * 64);
    treasure->length = 0;

    // Prepare to hoist the binary sails and set a course for the treasure island.
    while (number > 0) {
        // Avast! A land sighting! Add the next binary digit to our booty.
        treasure->digits[treasure->length++] = (number % 2) + '0';
        number /= 2;
    }

    // Shiver me timbers! Reverse the binary digits to reveal the true treasure.
    for (int i = 0; i < treasure->length / 2; i++) {
        char temp = treasure->digits[i];
        treasure->digits[i] = treasure->digits[treasure->length - i - 1];
        treasure->digits[treasure->length - i - 1] = temp;
    }
}