//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define BUF_SIZE 100
#define INT_PER_BUF 100

int main() {
    int input[1000], output[100], index = 0, buffer[INT_PER_BUF], count = 0;

    // Read input sequence
    for (int i = 0; i < 1000; i++) {
        input[i] = (int)getchar();
        if (input[i] < -128 || input[i] > 127) {
            printf("Invalid input: %d\n", input[i]);
            return 1;
        }
    }

    // Initialize first output integer
    output[0] = input[0];

    // Compress sequence
    for (int i = 1; i < 1000; i++) {
        // Check if current integer is the same as previous one
        if (input[i] == input[i - 1]) {
            // If so, increment count
            count++;
        } else {
            // Otherwise, write current buffer to output sequence and reset count
            if (count > 0) {
                buffer[index++] = count;
                output[index++] = input[i - 1];
                count = 0;
            } else {
                output[index++] = input[i];
            }
        }

        // Fill buffer with new integers if it's full
        if (index == BUF_SIZE) {
            for (int j = 0; j < INT_PER_BUF; j++) {
                printf("%d ", buffer[j]);
            }
            printf("%d\n", output[index - 1]);
            index = 0;
        }
    }

    // Write remaining buffer to output sequence
    if (index > 0) {
        for (int j = 0; j < index; j++) {
            printf("%d ", buffer[j]);
        }
        printf("%d\n", output[index - 1]);
    }

    // Write final output sequence
    for (int i = 0; i < index; i++) {
        printf("%d ", output[i]);
    }

    return 0;
}