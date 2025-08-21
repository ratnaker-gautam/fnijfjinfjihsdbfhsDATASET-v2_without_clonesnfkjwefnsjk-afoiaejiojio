//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define THREAD_COUNT 4
#define BUFFER_SIZE 256

typedef struct {
    char* input;
    char* output;
    char key;
    int start;
    int end;
} ThreadData;

void* encrypt(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    
    for (int i = data->start; i < data->end; i++) {
        data->output[i] = data->input[i] ^ data->key; // XOR encryption
    }
    
    pthread_exit(0);
}

int main() {
    char input[BUFFER_SIZE];
    char output[BUFFER_SIZE];
    char key = 'K'; // Simple key for XOR encryption
    pthread_t threads[THREAD_COUNT];
    ThreadData threadData[THREAD_COUNT];
    
    // Initializing output array
    memset(output, 0, sizeof(output));

    // Input the message to encrypt
    printf("Enter a message to encrypt: ");
    fgets(input, BUFFER_SIZE, stdin);

    int inputLength = strlen(input);
    int segmentSize = (inputLength / THREAD_COUNT) + (inputLength % THREAD_COUNT != 0 ? 1 : 0);

    // Creating threads for encryption
    for (int i = 0; i < THREAD_COUNT; i++) {
        threadData[i].input = input;
        threadData[i].output = output;
        threadData[i].key = key;
        threadData[i].start = i * segmentSize;
        threadData[i].end = (i + 1) * segmentSize < inputLength ? (i + 1) * segmentSize : inputLength;
        
        if (pthread_create(&threads[i], NULL, encrypt, (void*)&threadData[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Joining threads
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    // Output the encrypted message
    printf("Encrypted message: ");
    for (int i = 0; i < inputLength; i++) {
        printf("%02x ", (unsigned char)output[i]);
    }
    printf("\n");

    // Decrypting the message for verification
    char decryptedOutput[BUFFER_SIZE];
    memset(decryptedOutput, 0, sizeof(decryptedOutput));

    // Creating threads for decryption
    for (int i = 0; i < THREAD_COUNT; i++) {
        threadData[i].input = output;
        threadData[i].output = decryptedOutput;
        threadData[i].key = key;
        threadData[i].start = i * segmentSize;
        threadData[i].end = (i + 1) * segmentSize < inputLength ? (i + 1) * segmentSize : inputLength;

        if (pthread_create(&threads[i], NULL, encrypt, (void*)&threadData[i]) != 0) {
            fprintf(stderr, "Error creating thread %d for decryption\n", i);
            return 1;
        }
    }

    // Joining threads for decryption
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    // Output the decrypted message
    printf("Decrypted message: %s\n", decryptedOutput);

    return 0;
}