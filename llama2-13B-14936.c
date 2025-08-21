//LLAMA2-13B DATASET v1.0 Category: Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SURPRISED 1

int main() {
    int i, j, k, l;
    char str[100];
    char *p;

    // Initialize variables
    for (i = 0; i < 10; i++) {
        str[i] = 'a' + (rand() % 26);
    }
    str[10] = '\0';

    // Surprise!
    if (SURPRISED) {
        printf("O_O\n");
        for (i = 0; i < 10; i++) {
            printf("%c", str[i]);
        }
        printf("\n");
    } else {
        printf("😱\n");
        for (i = 0; i < 10; i++) {
            printf("%c", str[i]);
        }
        printf("\n");
    }

    // Play a trick on the user
    for (i = 0; i < 10; i++) {
        p = str + i;
        if (*p == 'a') {
            *p = 'Z';
        } else {
            *p = 'a';
        }
    }

    // Print the modified string
    for (i = 0; i < 10; i++) {
        printf("%c", str[i]);
    }
    printf("\n");

    return 0;
}