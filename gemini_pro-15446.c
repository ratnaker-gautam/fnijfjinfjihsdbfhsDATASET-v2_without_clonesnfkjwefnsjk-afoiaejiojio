//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Turing machine states
#define STATE_START 1
#define STATE_READ 2
#define STATE_WRITE 3
#define STATE_HALT 4

// Turing machine tape
#define TAPE_SIZE 1024
char tape[TAPE_SIZE];

// Turing machine head
int head = 0;

// Turing machine transition function
void transition(int state) {
    switch (state) {
        case STATE_START:
            if (tape[head] == '0') {
                head++;
                state = STATE_READ;
            } else {
                head--;
                state = STATE_HALT;
            }
            break;
        case STATE_READ:
            if (tape[head] == '0') {
                tape[head] = '1';
                head++;
            } else {
                tape[head] = '0';
                head--;
            }
            state = STATE_WRITE;
            break;
        case STATE_WRITE:
            if (tape[head] == '0') {
                head++;
                state = STATE_READ;
            } else {
                head--;
                state = STATE_HALT;
            }
            break;
        case STATE_HALT:
            break;
    }
}

// Turing machine main loop
int main() {
    // Initialize the tape
    memset(tape, '0', TAPE_SIZE);

    // Turing machine state
    int state = STATE_START;

    // Run the Turing machine
    while (state != STATE_HALT) {
        transition(state);
    }

    // Print the encrypted tape
    printf("%s\n", tape);

    return 0;
}