//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <qrencode.h>

#define MAX_THREADS 5
#define BUFFER_SIZE 256

typedef struct {
    char *text;
    int thread_id;
} thread_data_t;

void *generate_qr_code(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    QRcode *qrcode;

    // Generate QR code
    qrcode = QRcode_encodeString(data->text, 0, QR_ECLEVEL_L, QR_MODE_8, 1);
    if (qrcode == NULL) {
        fprintf(stderr, "Failed to generate QR code for thread %d\n", data->thread_id);
        pthread_exit(NULL);
    }

    // Print QR code to console
    printf("QR Code for Thread %d (Text: %s):\n", data->thread_id, data->text);
    for (int y = 0; y < qrcode->width; y++) {
        for (int x = 0; x < qrcode->width; x++) {
            putchar((qrcode->data[y * qrcode->width + x] & 0x01) ? '#' : ' ');
        }
        putchar('\n');
    }

    QRcode_free(qrcode);
    pthread_exit(NULL);
}

void create_worker_threads(char *texts[], int count) {
    pthread_t threads[MAX_THREADS];
    thread_data_t thread_data[MAX_THREADS];

    for (int i = 0; i < count; i++) {
        thread_data[i].text = texts[i];
        thread_data[i].thread_id = i;

        if (pthread_create(&threads[i], NULL, generate_qr_code, (void *)&thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < count; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <text1> <text2> ... <textN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int input_count = argc - 1;
    if (input_count > MAX_THREADS) {
        input_count = MAX_THREADS;
    }

    create_worker_threads(&argv[1], input_count);

    return EXIT_SUCCESS;
}