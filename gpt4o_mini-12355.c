//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <qrencode.h>

#define MAX_THREADS 10

typedef struct {
    char *data;
    int thread_id;
} qr_thread_data;

void* generate_qr_code(void* arg) {
    qr_thread_data *data = (qr_thread_data *)arg;
    QRcode *qr;
    
    qr = QRcode_encodeString(data->data, 0, QR_ECLEVEL_L, QR_MODE_8, 1);
    if (qr != NULL) {
        printf("Thread %d: QR Code for '%s' generated successfully!\n", data->thread_id, data->data);
        
        // Display QR code as an ASCII representation on the terminal
        for (int i = 0; i < qr->width; i++) {
            for (int j = 0; j < qr->width; j++) {
                putchar(qr->data[i * qr->width + j] & 1 ? '█' : ' '); // Block character for QR dark module
            }
            putchar('\n');
        }
        QRcode_free(qr);
    } else {
        fprintf(stderr, "Thread %d: Failed to generate QR Code for '%s'.\n", data->thread_id, data->data);
    }
    
    free(data->data);
    free(data);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int thread_count = 0;

    char *input_data[MAX_THREADS] = {
        "Hello, World!",
        "OpenAI GPT-3",
        "QR Code Generator",
        "Multithreading in C",
        "Programming is Fun!",
        "Sample QR Code 1",
        "Sample QR Code 2",
        "Sample QR Code 3",
        "Sample QR Code 4",
        "Sample QR Code 5"
    };

    for (int i = 0; i < MAX_THREADS; i++) {
        if (thread_count >= MAX_THREADS) break;

        qr_thread_data *data = malloc(sizeof(qr_thread_data));
        if (!data) {
            fprintf(stderr, "Failed to allocate memory for thread data\n");
            return EXIT_FAILURE;
        }

        data->data = strdup(input_data[i]);
        data->thread_id = i;

        if (pthread_create(&threads[i], NULL, generate_qr_code, data) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            free(data->data);
            free(data);
            return EXIT_FAILURE;
        }
        thread_count++;
    }

    // Waiting for all threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All QR codes generated successfully!\n");
    return EXIT_SUCCESS;
}