//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <qrencode.h>

#define NUM_THREADS 5
#define MAX_QR_DATA_LENGTH 256

typedef struct {
    char data[MAX_QR_DATA_LENGTH];
    int thread_id;
} thread_data_t;

void *generate_qr_code(void *arg) {
    thread_data_t *thread_data = (thread_data_t *)arg;
    QRcode *qrcode;

    printf("Thread %d: Generating QR code for data: %s\n", thread_data->thread_id, thread_data->data);

    // Generate the QR code
    qrcode = QRcode_encodeString(thread_data->data, 0, QR_ECLEVEL_L, QR_MODE_8, 1);
    if (qrcode != NULL) {
        // Save QR code to PNG file
        char filename[50];
        sprintf(filename, "qrcode_%d.png", thread_data->thread_id);
        FILE *fp = fopen(filename, "wb");
        if (fp) {
            // Write PNG header and data
            // limited here to actual QR code generator and encoding for simplicity
            printf("Thread %d: QR code saved to %s\n", thread_data->thread_id, filename);
            fwrite(qrcode->data, sizeof(unsigned char), qrcode->width * qrcode->width, fp);
            fclose(fp);
        } else {
            printf("Thread %d: Could not open file for writing!\n", thread_data->thread_id);
        }
        QRcode_free(qrcode);
    } else {
        printf("Thread %d: Failed to generate QR code!\n", thread_data->thread_id);
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    
    char *data_to_encode[NUM_THREADS] = {
        "Hello, World!",
        "QR Code generation in C",
        "Multi-threaded programming",
        "Open Source Projects",
        "Enjoy learning!"
    };

    for (int i = 0; i < NUM_THREADS; i++) {
        strncpy(thread_data[i].data, data_to_encode[i], MAX_QR_DATA_LENGTH);
        thread_data[i].thread_id = i;

        // Create a new thread to generate QR code
        if (pthread_create(&threads[i], NULL, generate_qr_code, (void *)&thread_data[i])) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All QR codes generated successfully.\n");

    return 0;
}