//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQ_LENGTH 1000
#define BUFFER_SIZE 512
#define NUM_READS 5

typedef struct {
    unsigned char data[BUFFER_SIZE];
    size_t head;
    size_t tail;
} circular_buffer;

unsigned char dna_table[4] = { 'A', 'C', 'G', 'T' };

void init_cb(circular_buffer *cb) {
    cb->head = 0;
    cb->tail = 0;
}

size_t cb_space(const circular_buffer *cb) {
    return (BUFFER_SIZE + cb->head - cb->tail) % BUFFER_SIZE;
}

void cb_write(circular_buffer *cb, unsigned char data) {
    size_t space = cb_space(cb);

    if (space) {
        cb->data[cb->tail] = data;
        cb->tail = (cb->tail + 1) % BUFFER_SIZE;
    }
}

unsigned char cb_read(circular_buffer *cb) {
    unsigned char data;

    if (cb_space(cb)) {
        data = cb->data[cb->head];
        cb->head = (cb->head + 1) % BUFFER_SIZE;
    } else {
        data = '\0';
    }

    return data;
}

void gen_dna_seq(unsigned char *seq, size_t len) {
    unsigned char table[4] = { 0 };
    unsigned int state = 0x12345678;

    for (size_t i = 0; i < len; ++i) {
        if (state & 1) {
            seq[i] = dna_table[(state >> 2) & 3];
        } else {
            seq[i] = dna_table[(state >> 1) & 3];
        }

        state = (state >> 2) | (state << 30);
    }
}

int main() {
    srand(time(NULL));

    circular_buffer read_buffer;
    init_cb(&read_buffer);

    unsigned char dna_seq[SEQ_LENGTH];
    gen_dna_seq(dna_seq, SEQ_LENGTH);

    printf("Generated DNA sequence:\n");
    for (size_t i = 0; i < SEQ_LENGTH; ++i) {
        printf("%c", dna_seq[i]);
    }
    printf("\n");

    for (int i = 0; i < NUM_READS; ++i) {
        size_t len = rand() % (SEQ_LENGTH / 50) * 50 + 50;
        printf("\nRead %d (length %d):\n", i + 1, len);

        for (size_t j = 0; j < len; ++j) {
            unsigned char base = cb_read(&read_buffer);
            printf("%c", base);
            cb_write(&read_buffer, dna_seq[read_buffer.head]);
            read_buffer.head = (read_buffer.head + 1) % BUFFER_SIZE;
        }
    }

    return 0;
}