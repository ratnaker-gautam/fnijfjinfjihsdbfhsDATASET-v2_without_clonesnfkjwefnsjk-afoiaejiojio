//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: genius
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <assert.h>
#include <limits.h>
#include <unistd.h>
#include <sys/mman.h>
#include <x86intrin.h>

#define BLOCK_SIZE 64
#define N 1024 * 1024

typedef uint8_t byte;
typedef struct {
    byte data[N];
} block;

static block* blocks;
static size_t size;

void init() {
    size = N / BLOCK_SIZE;
    blocks = mmap(NULL, sizeof(block) * size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (blocks == MAP_FAILED) {
        fprintf(stderr, "mmap failed\n");
        exit(EXIT_FAILURE);
    }
}

void fill(int index, byte value) {
    assert(index >= 0 && index < size);
    blocks[index].data[0] = value;
}

byte load(int index) {
    assert(index >= 0 && index < size);
    return blocks[index].data[0];
}

void add(int a, int b) {
    byte res;
    __m128i a_mm = _mm_loadu_si128((__m128i*) &blocks[a].data[0]);
    __m128i b_mm = _mm_loadu_si128((__m128i*) &blocks[b].data[0]);
    __m128i result_mm = _mm_add_epi32(a_mm, b_mm);
    _mm_storeu_si128((__m128i*) &blocks[a].data[0], result_mm);
    res = _mm_cvtsi128_si32(result_mm);
}

void print_block(int index) {
    printf("Block %d: ", index);
    for (int i = 0; i < 16; i++) {
        if (i != 0) printf(" ");
        printf("%hhu", blocks[index].data[i]);
    }
    printf("\n");
}

int main() {
    init();

    fill(0, 0xAA);
    fill(1, 0x55);

    add(0, 1);

    print_block(0);

    munmap(blocks, sizeof(block) * size);

    return 0;
}