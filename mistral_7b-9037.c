//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WINDOW_SIZE 10
#define BUFFER_SIZE (WINDOW_SIZE + 1)

typedef struct {
    int32_t buffer[BUFFER_SIZE];
    size_t head;
    size_t tail;
} rolling_mean_t;

void rolling_mean_init(rolling_mean_t *rm) {
    rm->head = 0;
    rm->tail = 0;
}

void rolling_mean_push(rolling_mean_t *rm, int32_t value) {
    rm->buffer[rm->tail] = value;

    if (++rm->tail == BUFFER_SIZE) {
        rm->tail = 0;
    }

    if (++rm->head == BUFFER_SIZE) {
        rm->head = 0;
    }

    if (rm->head != rm->tail) {
        int32_t sum = 0;
        size_t window_size = rm->tail - rm->head;

        for (size_t i = rm->head; i < rm->tail; i++) {
            sum += rm->buffer[i];
        }

        rm->buffer[rm->head] = sum / window_size;
    }
}

int main() {
    rolling_mean_t rm;
    rolling_mean_init(&rm);

    for (int i = 0; i < 50; i++) {
        int32_t value = rand() % 100;
        rolling_mean_push(&rm, value);
        printf("Rolling mean: %d\n", rm.buffer[rm.head]);
    }

    return 0;
}