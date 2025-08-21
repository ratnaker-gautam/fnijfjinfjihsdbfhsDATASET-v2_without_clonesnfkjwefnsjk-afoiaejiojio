//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: random
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1024
#define M 32
#define K 20

typedef struct {
    uint8_t data[N];
    size_t len;
} pack_t;

void pack(pack_t* p, uint8_t* data, size_t len) {
    size_t i, j, k;
    uint8_t c, d;

    for (i = 0; i < N; i++) {
        p->data[i] = data[i];
    }

    for (i = 0; i < len; i++) {
        c = data[i];
        d = p->data[i];

        for (j = 0; j < K; j++) {
            if (c == p->data[i + j]) {
                p->data[i + j] = d;
                break;
            }
        }
    }

    p->len = len;
}

void unpack(pack_t* p, uint8_t* data, size_t len) {
    size_t i, j, k;
    uint8_t c, d;

    for (i = 0; i < len; i++) {
        c = p->data[i];

        for (j = 0; j < K; j++) {
            if (c == p->data[i + j]) {
                d = p->data[i + j];
                break;
            }
        }

        data[i] = d;
    }
}

int main() {
    pack_t p;
    uint8_t data[N];
    size_t len = strlen(data);

    srand(time(NULL));

    for (size_t i = 0; i < len; i++) {
        data[i] = rand() % 256;
    }

    pack(&p, data, len);

    uint8_t* out = (uint8_t*)malloc(len * sizeof(uint8_t));

    unpack(&p, out, len);

    for (size_t i = 0; i < len; i++) {
        printf("%d ", out[i]);
    }

    free(out);

    return 0;
}