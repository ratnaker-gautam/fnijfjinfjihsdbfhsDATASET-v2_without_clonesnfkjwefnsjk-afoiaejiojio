//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MAX_BITS 32

typedef struct {
    int num;
    int bits;
} number_t;

int main() {
    srand(time(NULL));

    number_t numbers[MAX_NUMBERS];
    int num_count = 0;

    while (num_count < MAX_NUMBERS) {
        int num = rand() % 1000;
        int bits = rand() % (MAX_BITS + 1);

        if (num == 0) {
            bits = 1;
        }

        number_t new_num;
        new_num.num = num;
        new_num.bits = bits;

        int i;
        for (i = 0; i < num_count; i++) {
            if (numbers[i].num == num && numbers[i].bits == bits) {
                break;
            }
        }

        if (i == num_count) {
            numbers[num_count] = new_num;
            num_count++;
        }
    }

    printf("Numbers:\n");
    for (int i = 0; i < num_count; i++) {
        printf("%d (%d bits)\n", numbers[i].num, numbers[i].bits);
    }

    return 0;
}