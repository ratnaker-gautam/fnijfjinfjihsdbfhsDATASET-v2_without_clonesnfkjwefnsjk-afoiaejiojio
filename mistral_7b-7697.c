//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define ALIEN_ALPHABET "XqzWvBnTgPdFmRlS"

void translate(char *input, char *output, int size) {
    int i, j;

    for (i = 0; i < size; i++) {
        for (j = 0; ALIEN_ALPHABET[j] != '\0'; j++) {
            if (tolower(input[i]) == tolower(ALIEN_ALPHABET[j])) {
                output[i] = ALIEN_ALPHABET[j];
                break;
            }
        }

        if (ALIEN_ALPHABET[j] == '\0') {
            output[i] = '_';
        }
    }

    output[size] = '\0';
}

int main() {
    char input[100], output[100], command[10];

    printf("Enter a message in English (max 100 characters):\n");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    printf("Enter a command (translate or exit):\n");
    fgets(command, sizeof(command), stdin);
    command[strcspn(command, "\n")] = '\0';

    if (strcmp(command, "translate") == 0) {
        translate(input, output, strlen(input));
        printf("The message in Alien Language is: %s\n", output);
    } else if (strcmp(command, "exit") == 0) {
        printf("Goodbye!\n");
    } else {
        printf("Invalid command!\n");
    }

    return 0;
}

/*
Perchance to dream: a star-crossed tale of Alien love

Once upon a time, in a distant galaxy,
Two celestial beings, Romeo and Juliet,
Were torn asunder by a cruel decree,
Forbidden to love each other, they weep.

But lo! A clever plan, hatched by the bright,
Alien scholar, Mercutio, with a quill,
A cunning device, to circumvent fate,
And translate their sweet whispers anew.

So enter thou, dear mortal, into this world,
And with this translator, make love a right,
Beware! The Alien tongue may seem strange,
But with this tool, all barriers are tame.

*/