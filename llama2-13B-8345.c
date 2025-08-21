//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define INVASIVE_STYLE 1

int main() {
    int i, j, k;
    char buffer[100];
    char *p;

    // Invasive style, let's start!
    if (INVASIVE_STYLE) {
        // Randomly replace some characters with invasive species
        for (i = 0; i < 100; i++) {
            if (rand() % 2) {
                buffer[i] = 'X';
            } else {
                buffer[i] = 'O';
            }
        }
    } else {
        // Normal, boring code
        for (i = 0; i < 100; i++) {
            buffer[i] = 'A';
        }
    }

    // Invasive style, let's continue!
    for (j = 0; j < 100; j++) {
        if (rand() % 2) {
            p = buffer + j;
            *p = 'B';
        }
    }

    // Invasive style, let's finish with a bang!
    for (k = 0; k < 100; k++) {
        if (rand() % 2) {
            p = buffer + k;
            *p = 'C';
        }
    }

    // Print the result
    printf("%s\n", buffer);

    return 0;
}