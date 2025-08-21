//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Shannon's Noisy-Channel Coding Theorem Example
// Simulate transmitting a message over a noisy channel with a known bit error rate

int main() {
    // Source message: "Hello, Claude Shannon!"
    char *source_message = "Hello, Claude Shannon!";

    // Channel bit error rate (probability of flipping a bit)
    double bit_error_rate = 0.1;

    // Transmission channel: simulate bit flips
    int transmitted_message_length = strlen(source_message);
    char transmitted_message[transmitted_message_length + 1];
    for (int i = 0; i < transmitted_message_length; i++) {
        // Flip each bit with probability bit_error_rate
        if ((double)rand() / RAND_MAX < bit_error_rate) {
            transmitted_message[i] = source_message[i] == '0' ? '1' : '0';
        } else {
            transmitted_message[i] = source_message[i];
        }
    }
    transmitted_message[transmitted_message_length] = '\0';

    // Receiver: decode the message
    char received_message[transmitted_message_length + 1];
    int num_errors = 0;
    for (int i = 0; i < transmitted_message_length; i++) {
        // Majority vote decoder: assume the correct bit is the one that appears most often
        int bit_count = 0;
        for (int j = 0; j < transmitted_message_length; j++) {
            if (transmitted_message[j] == source_message[i]) {
                bit_count++;
            }
        }
        received_message[i] = bit_count > transmitted_message_length / 2 ? source_message[i] : source_message[i] == '0' ? '1' : '0';
        if (received_message[i] != source_message[i]) {
            num_errors++;
        }
    }
    received_message[transmitted_message_length] = '\0';

    // Calculate the bit error rate
    double received_bit_error_rate = (double)num_errors / transmitted_message_length;

    // Print the results
    printf("Source message: %s\n", source_message);
    printf("Transmitted message: %s\n", transmitted_message);
    printf("Received message: %s\n", received_message);
    printf("Bit error rate: %.2f%%\n", received_bit_error_rate * 100);

    return 0;
}