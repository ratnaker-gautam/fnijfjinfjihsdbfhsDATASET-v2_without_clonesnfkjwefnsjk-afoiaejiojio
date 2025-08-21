//MISTRAL-7B DATASET v1.0 Category: URL Sanitizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STATE 128
#define MAX_INPUT 256
#define MAX_OUTPUT 128

typedef struct {
    unsigned char state;
    unsigned char input;
    unsigned char output;
} Transition;

Transition url_fsm[MAX_STATE][MAX_INPUT];

void init_fsm() {
    unsigned char i, j;

    for (i = 0; i < MAX_STATE; i++) {
        for (j = 0; j < MAX_INPUT; j++) {
            url_fsm[i][j].state = i;
            url_fsm[i][j].input = j;
            url_fsm[i][j].output = 0;
        }
    }

    url_fsm[0]['/'].output = 1;
    url_fsm[0]['h'].state = 1;
    url_fsm[0]['t'].state = 1;
    url_fsm[0]['t'].output = 1;
    url_fsm[1]['p'].state = 2;
    url_fsm[1][':'].output = 1;
    url_fsm[1]['/'].output = 1;
    url_fsm[2]['/'].output = 1;
    url_fsm[2]['/'].state = 3;
    url_fsm[3]['/'].state = 3;

    for (i = 0; i < 62; i++) {
        url_fsm[3][i + 'A'].state = 4;
        url_fsm[3][i + 'A'].output = 1;
    }

    url_fsm[4]['/'].state = 3;
}

void sanitize_url(char *input) {
    unsigned char state = 0;
    char output[MAX_OUTPUT] = {0};

    init_fsm();

    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i]) || input[i] == '.' || input[i] == '/' || input[i] == '-') {
            state = url_fsm[state][input[i]].state;
            if (url_fsm[state][input[i]].output) {
                output[strlen(output)] = input[i];
            }
        } else {
            printf("Invalid character: %c\n", input[i]);
            break;
        }
    }

    printf("Sanitized URL: %s\n", output);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <URL to sanitize>\n", argv[0]);
        return 1;
    }

    sanitize_url(argv[1]);

    return 0;
}