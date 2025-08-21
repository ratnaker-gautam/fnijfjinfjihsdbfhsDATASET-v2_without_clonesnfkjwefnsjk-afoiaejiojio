//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: excited
// Brace yourself for the wildest C syntax parsing adventure! 🎉🌈🦄

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our very own Syntax Ninja! 🥷
typedef struct SyntaxNinja {
    char *input;      // The magical input code we're parsing
    int index;         // Stealthily jumping through the code
    int length;        // Knows the secret length of the code
} SyntaxNinja;

// The main stage where the parsing spectacle unfolds! ✨
int main() {
    // Let's set the stage with a snippet of C code
    char *code = "int main() { int a = 10; }";

    // Summon our Syntax Ninja! 🥷
    SyntaxNinja ninja;
    ninja.input = code;
    ninja.index = 0;
    ninja.length = strlen(code);

    // Time to parse the code like a pro! 🚀
    while (ninja.index < ninja.length) {

        // 🗝️ Unlocking the secrets of the code...

        if (strncmp(ninja.input + ninja.index, "int", 3) == 0) {
            printf("Found an integer declaration! 💰\n");
            ninja.index += 3;
        } else if (strncmp(ninja.input + ninja.index, "main", 4) == 0) {
            printf("Spotted the main function! 🎯\n");
            ninja.index += 4;
        } else if (strncmp(ninja.input + ninja.index, "{", 1) == 0) {
            printf("Hey, we're entering a magical block! 🎩\n");
            ninja.index += 1;
        } else if (strncmp(ninja.input + ninja.index, "}", 1) == 0) {
            printf("Exiting the block, mission accomplished! 🚀\n");
            ninja.index += 1;
        } else if (strncmp(ninja.input + ninja.index, "=", 1) == 0) {
            printf("Assignment operator detected! Gleich =! ⚖️\n");
            ninja.index += 1;
        } else if (strncmp(ninja.input + ninja.index, ";", 1) == 0) {
            printf("Statement terminator; like a superhero's cape! 🦸\n");
            ninja.index += 1;
        } else {
            printf("Unrecognized character! 🕵️‍♂️🕵️‍♀️\n");
            ninja.index += 1;
        }
    }

    printf("Whew! Parsing complete! 🏁\n");
    return 0;
}