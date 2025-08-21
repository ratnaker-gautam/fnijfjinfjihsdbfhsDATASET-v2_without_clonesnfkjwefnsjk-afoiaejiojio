//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: random
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define ALIEN_ABC "Xqw!rT%$#@lPo|/G&*JK,QZ"

int aliens_understand_human(char *human_speech) {
    int i, j;
    char alien_speech[100];

    // Transform human speech into alien speech
    for (i = 0; human_speech[i] != '\0'; i++) {
        if (isalpha(human_speech[i])) {
            for (j = 0; ALIEN_ABC[j] != '\0'; j++) {
                if (tolower(human_speech[i]) == tolower(ALIEN_ABC[j])) {
                    alien_speech[i] = ALIEN_ABC[j];
                    break;
                }
            }
        } else {
            alien_speech[i] = human_speech[i];
        }
    }
    alien_speech[i] = '\0';

    // Print alien speech for debugging purposes
    printf("Alien speech: %s\n", alien_speech);

    // Check if alien speech matches a greeting
    if (strstr(alien_speech, "Xqw!r T%$#@ lP|/ G&*JK,QZ") != NULL ||
        strstr(alien_speech, "lPo|/ G&*JK,QZ Xqw!r T%$#@ lP|/") != NULL) {
        printf("Greetings, esteemed alien! I understand you.\n");
        return 1;
    }

    printf("Sorry, I cannot understand you.\n");
    return 0;
}

int main() {
    char human_speech[100];

    printf("Human: ");
    fgets(human_speech, sizeof(human_speech), stdin);
    human_speech[strcspn(human_speech, "\n")] = '\0';

    if (aliens_understand_human(human_speech)) {
        printf("Alien: Greetings, human! Let us exchange knowledge.\n");
    } else {
        printf("Alien: Rrraargh! Unintelligible human noise. I must depart.\n");
    }

    return 0;
}