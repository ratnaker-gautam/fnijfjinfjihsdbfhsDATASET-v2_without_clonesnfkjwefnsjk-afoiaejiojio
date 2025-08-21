//MISTRAL-7B DATASET v1.0 Category: System boot optimizer ; Style: mathematical
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#define PI 3.14159265358979323846
#define EPSILON 0.000001
#define BUF_SIZE 512

volatile uint16_t *vid = (uint16_t *)0xB8000;
volatile uint16_t *pmm = (uint16_t *)0x1000;

void clear_screen() {
    for (int i = 0; i < BUF_SIZE; i++) {
        vid[i] = 0x2020;
    }
}

void init_pmm() {
    int32_t i, base, end;

    for (i = 0; i < 0x1000 / sizeof(int32_t); i++) {
        pmm[i] = 0;
    }

    base = 0x1000;
    end = 0x10000;
    pmm[base / sizeof(int32_t)] = base | 0x3;
    pmm[base / sizeof(int32_t) + 1] = end | 0x3;
}

void calculate_sqrt() {
    int32_t x = 0x10000000;
    int32_t guess, new_guess, i;

    for (i = 0; i < 50; i++) {
        guess = (guess + x / guess) >> 1;
        new_guess = (x / guess + guess) >> 1;

        if (abs(guess - new_guess) < EPSILON) {
            *vid = 0x0A54;
            *vid += (guess & 0xFFFF) << 8;
            break;
        }

        guess = new_guess;
    }
}

int main() {
    clear_screen();
    init_pmm();

    calculate_sqrt();

    for (;;) {
        asm volatile("hlt");
    }
}