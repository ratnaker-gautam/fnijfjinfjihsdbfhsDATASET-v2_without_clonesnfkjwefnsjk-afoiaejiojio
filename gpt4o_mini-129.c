//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define some error codes for our simulation
#define ERR_SIGNAL_LOST 1
#define ERR_ENCODING_FAILURE 2
#define ERR_DECODING_FAILURE 3
#define ERR_SUCCESS 0

// Function to simulate signal transmission
int transmit_signal(const char *signal) {
    if (strlen(signal) < 1) {
        fprintf(stderr, "Error: Signal is empty! (Signal lost)\n");
        return ERR_SIGNAL_LOST;
    }
    
    // Simulate random encoding failure
    if (rand() % 5 == 0) {
        fprintf(stderr, "Error: Encoding Failure on signal '%s'! (Failure in the encoding process)\n", signal);
        return ERR_ENCODING_FAILURE;
    }
    
    printf("Signal '%s' encoded successfully.\n", signal);
    return ERR_SUCCESS;
}

// Function to simulate reception of a signal
int receive_signal(int encoded_result) {
    if (encoded_result != ERR_SUCCESS) {
        if (encoded_result == ERR_ENCODING_FAILURE) {
            fprintf(stderr, "Ah! The signal could not be decoded...\n");
            return ERR_DECODING_FAILURE;
        }
        
        fprintf(stderr, "Signal transmission failed irreparably!\n");
        return ERR_SIGNAL_LOST;
    }

    // Simulate random decoding failure
    if (rand() % 5 == 0) {
        fprintf(stderr, "Error: Decoding Failure! (Signal may be corrupted)\n");
        return ERR_DECODING_FAILURE;
    }

    printf("Signal received and decoded successfully!\n");
    return ERR_SUCCESS;
}

// Main program
int main() {
    srand(time(NULL)); // Seed the rand function
    
    const char *messages[] = {
        "Hello, World!",
        "Signal Processing",
        "Information Theory",
        "Probability and Statistics",
        "Shannon's Entropy"
    };
    
    int result;
    
    for (int i = 0; i < sizeof(messages) / sizeof(messages[0]); i++) {
        printf("Transmitting message [%d]: %s\n", i + 1, messages[i]);
        
        result = transmit_signal(messages[i]);
        
        // Handle signal transmission result
        if (result != ERR_SUCCESS) {
            fprintf(stderr, "Transmission failed for message [%d].\n", i + 1);
            continue; // Skip to the next message
        }
        
        result = receive_signal(result);
        
        // Handle reception result
        if (result != ERR_SUCCESS) {
            fprintf(stderr, "Reception failed for message [%d].\n", i + 1);
            continue; // Skip to the next message
        }
        
        printf("Message [%d] processed without issue!\n\n", i + 1);
    }
    
    printf("Transmission cycle completed. End of messages.\n");
    return 0;
}