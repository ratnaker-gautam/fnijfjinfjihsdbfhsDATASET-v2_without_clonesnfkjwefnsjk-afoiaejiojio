//GPT-4o-mini DATASET v1.0 Category: File Encryptor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_BUFFER 1024
#define SHIFT 3           // Shift for Caesar cipher
#define NUM_THREADS 4     // Number of threads to be used for encryption

typedef struct {
    char *input;
    char *output;
    int start;
    int end;
} ThreadData;

// Function to encrypt a portion of text using Caesar cipher
void *encrypt_text(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    FILE *out_file = fopen(data->output, "a");
    if (out_file == NULL) {
        perror("Could not open output file");
        pthread_exit(NULL);
    }

    for (int i = data->start; i < data->end; i++) {
        char c = data->input[i];
        if (c >= 'a' && c <= 'z') {
            // Encrypt lowercase letters
            c = (c - 'a' + SHIFT) % 26 + 'a';
        } else if (c >= 'A' && c <= 'Z') {
            // Encrypt uppercase letters
            c = (c - 'A' + SHIFT) % 26 + 'A';
        }
        
        fputc(c, out_file);
    }

    fclose(out_file);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Read the input file
    FILE *in_file = fopen(argv[1], "r");
    if (in_file == NULL) {
        perror("Could not open input file");
        return EXIT_FAILURE;
    }

    char *buffer = malloc(MAX_BUFFER);
    if (buffer == NULL) {
        perror("Memory allocation failed");
        fclose(in_file);
        return EXIT_FAILURE;
    }

    fread(buffer, 1, MAX_BUFFER, in_file);
    fclose(in_file);

    int length = strlen(buffer);
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    // Create threads to encrypt different parts of the buffer
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].input = buffer;
        thread_data[i].output = argv[2];
        thread_data[i].start = (length / NUM_THREADS) * i;
        thread_data[i].end = (i == NUM_THREADS - 1) ? length : (length / NUM_THREADS) * (i + 1);
        
        // Create a thread for encryption
        if (pthread_create(&threads[i], NULL, encrypt_text, &thread_data[i]) != 0) {
            perror("Failed to create thread");
            free(buffer);
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    free(buffer);
    printf("Encryption complete. Encrypted data saved to %s\n", argv[2]);
    return EXIT_SUCCESS;
}