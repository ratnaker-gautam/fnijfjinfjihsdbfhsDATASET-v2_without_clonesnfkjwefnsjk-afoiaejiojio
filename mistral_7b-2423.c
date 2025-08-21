//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define NAND_SIZE 10
#define DELAY 10000

typedef struct {
    bool q[NAND_SIZE];
} ShiftRegister;

void shift_left(ShiftRegister *sr) {
    bool q0 = sr->q[NAND_SIZE-1];
    for (int i = NAND_SIZE-1; i > 0; i--) {
        sr->q[i] = sr->q[i-1];
    }
    sr->q[0] = q0;
}

void nand_gate(ShiftRegister *sr, int a_pos, int b_pos, int out_pos) {
    shift_left(sr);
    sr->q[a_pos] = !sr->q[a_pos];
    shift_left(sr);
    sr->q[b_pos] = !sr->q[b_pos];
    shift_left(sr);
    sr->q[out_pos] = sr->q[a_pos] && sr->q[b_pos];
}

int main() {
    ShiftRegister sr;
    int a_pos = 0, b_pos = 1, out_pos = 2;

    memset(sr.q, 0, sizeof(sr.q));

    for (int i = 0; i < 5; i++) {
        nand_gate(&sr, a_pos, b_pos, out_pos);
        printf("Input A: %d, Input B: %d, Output: %d\n", sr.q[a_pos], sr.q[b_pos], sr.q[out_pos]);

        usleep(DELAY);

        if (i % 2 == 0) {
            a_pos++;
            if (a_pos >= NAND_SIZE) a_pos = 0;
        } else {
            b_pos++;
            if (b_pos >= NAND_SIZE) b_pos = 0;
        }
    }

    return 0;
}