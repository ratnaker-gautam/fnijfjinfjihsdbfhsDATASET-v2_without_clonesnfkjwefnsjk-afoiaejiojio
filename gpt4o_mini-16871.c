//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qrencode.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_THREADS 5
#define BUFFER_SIZE 1024

typedef struct {
    char *input; // Input data for the QR code
    int id;      // Thread ID
} thread_data;

void *generate_qr_code(void *arg) {
    thread_data *data = (thread_data *)arg;
    QRcode *qrcode;
    char filename[BUFFER_SIZE];
    
    // Generate QR code
    qrcode = QRcode_encodeString(data->input, 0, QR_ECLEVEL_L, QR_MODE_8, 1);
    if (qrcode == NULL) {
        fprintf(stderr, "Failed to generate QR Code for thread %d: %s\n", data->id, data->input);
        pthread_exit(NULL);
    }

    // Create filename based on thread ID
    snprintf(filename, sizeof(filename), "qrcode_%d.png", data->id);
    
    // Here we would normally save the QR code to a PNG. 
    // For demonstration, just output the QR code to the console
    printf("Thread %d: QR code generated for input: %s\n", data->id, data->input);
    
    // Simulating saving the QR code (Would use an external library in real case)
    // Example: SaveQRToPNG(filename, qrcode);
    
    // Freeing the QR code memory
    QRcode_free(qrcode);
    
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];
    char input[BUFFER_SIZE];
    int i;
    
    printf("Welcome to Multi-threaded QR Code Generator!\n");
    
    for (i = 0; i < MAX_THREADS; i++) {
        printf("Enter text for QR code (Thread %d): ", i + 1);
        fgets(input, BUFFER_SIZE, stdin);
        
        // Remove newline character from input if present
        input[strcspn(input, "\n")] = 0;

        data[i].input = strdup(input);
        data[i].id = i + 1;

        // Create a new thread to generate QR code
        if (pthread_create(&threads[i], NULL, generate_qr_code, (void *)&data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i + 1);
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to finish
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
        free(data[i].input); // Free duplicated input string
    }

    printf("All QR codes generated. Exiting program.\n");
    return 0;
}