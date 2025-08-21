//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FRAME_SIZE 1024
#define MAX_FRAME_COUNT 100

typedef struct {
    int frame_count;
    char *frames[MAX_FRAME_COUNT];
} FrameSequence;

void add_frame(FrameSequence *sequence, char *frame) {
    if (sequence->frame_count >= MAX_FRAME_COUNT) {
        fprintf(stderr, "Error: Frame sequence is full.\n");
        exit(1);
    }

    sequence->frames[sequence->frame_count++] = strdup(frame);
}

unsigned int calculate_checksum(const char *data, int size) {
    unsigned int checksum = 0;

    for (int i = 0; i < size; i++) {
        checksum += data[i];
    }

    return checksum;
}

void print_checksums(FrameSequence *sequence) {
    for (int i = 0; i < sequence->frame_count; i++) {
        unsigned int checksum = calculate_checksum(sequence->frames[i], strlen(sequence->frames[i]));
        printf("Frame %d checksum: %08X\n", i + 1, checksum);
    }
}

int main() {
    FrameSequence sequence = {0};

    char input_buffer[MAX_FRAME_SIZE];
    while (fgets(input_buffer, MAX_FRAME_SIZE, stdin)!= NULL) {
        char *frame = strtok(input_buffer, "\r\n");

        if (frame == NULL) {
            continue;
        }

        add_frame(&sequence, frame);
    }

    print_checksums(&sequence);

    for (int i = 0; i < sequence.frame_count; i++) {
        free(sequence.frames[i]);
    }

    return 0;
}