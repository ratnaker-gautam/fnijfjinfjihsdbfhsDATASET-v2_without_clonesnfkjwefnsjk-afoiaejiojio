//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: Sherlock Holmes
// Dr. Watson, I am utilizing digital signal processing techniques to decipher a secret message.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    printf("Dr. Watson, I have intercepted a peculiar transmission.\n");

    // Obtain the encrypted signal
    int signal[10] = {1, 3, -2, 5, -7, 4, -6, 8, -5, 2};

    // Apply a low-pass filter to remove noise
    int filtered[10];
    for (int i = 0; i < 10; i++) {
        filtered[i] = 0;
        for (int j = 0; j < 10; j++) {
            filtered[i] += signal[j] * pow(0.5, abs(i - j));
        }
    }

    // Perform correlation with a known signature sequence
    int signature[5] = {1, 0, -1, 0, 1};
    int correlation[6];
    for (int i = 0; i < 6; i++) {
        correlation[i] = 0;
        for (int j = 0; j < 5; j++) {
            correlation[i] += filtered[i + j] * signature[j];
        }
    }

    // Identify the peak correlation value
    int max_index = 0;
    int max_value = correlation[0];
    for (int i = 1; i < 6; i++) {
        if (correlation[i] > max_value) {
            max_index = i;
            max_value = correlation[i];
        }
    }

    // Calculate the time offset of the message
    int time_offset = max_index - 5;

    // Extract the message from the filtered signal
    char message[1024];
    int char_index = 0;
    for (int i = time_offset; i < 10; i++) {
        if (filtered[i] > 0) {
            message[char_index++] = '1';
        } else {
            message[char_index++] = '0';
        }
    }
    message[char_index] = '\0';

    // Decode the binary message into ASCII
    printf("The decrypted message is: %s\n", message);

    return 0;
}