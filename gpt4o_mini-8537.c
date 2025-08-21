//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

// A whimsical tale in which a brave explorer tracks down a mystical file.
int main() {
    FILE *file;  // Our enchanted file pointer.
    char filename[] = "mystical_tales.txt";  // The name of the file we're searching for.
    char ch;  // A character to read from the file.
    int line_count = 0;  // To keep track of the number of lines we encounter.

    // The explorer sets out on their quest.
    printf("The brave explorer sets off to find the mystical file: '%s'\n", filename);

    // Attempting to open the file in read mode.
    file = fopen(filename, "r");
    if (file == NULL) {
        // Caught in the wilderness – the file is missing!
        perror("Ah! The mystical file has vanished into thin air!");
        fprintf(stderr, "Make sure '%s' exists in the current directory.\n", filename);
        exit(EXIT_FAILURE);  // The hero retreats in defeat.
    }

    // Hark! The explorer ventures forth, reading line by line.
    printf("The explorer has found the file and begins to unearth its secrets...\n");
    
    // The journey unfolds as we read the file.
    while ((ch = fgetc(file)) != EOF) {
        // Count lines as we read (a poetic measurement of our journey).
        if (ch == '\n') {
            line_count++;
        }
        putchar(ch);  // Print the character to the console, sharing the tale.

        // Artistic pause, as every hero deserves a moment to reflect.
        if (line_count % 5 == 0) {
            printf("\n... pausing to reflect on the brave journey so far ...\n");
        }
    }

    // The explorer finishes the adventure.
    printf("\nThe explorer has traversed the entire file, with a grand total of %d lines read.\n", line_count);

    // Winding down our journey, the explorer must say farewell.
    if (fclose(file) != 0) {
        perror("The explorer's farewell was bittersweet, as closing the file met with resistance.");
        exit(EXIT_FAILURE);
    }

    // The explorer returns home, tales in hand.
    printf("The explorer safely returns with wondrous tales from the mystical realms!\n");
    return 0;
}