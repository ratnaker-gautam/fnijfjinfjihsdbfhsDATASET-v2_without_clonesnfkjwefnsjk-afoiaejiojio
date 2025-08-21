//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdint.h>

#define IMAGE_WIDTH  512
#define IMAGE_HEIGHT 512

typedef struct {
    uint8_t *image;
    uint8_t *message;
    size_t message_length;
    size_t offset;
    pthread_mutex_t mutex;
} thread_data_t;

void *embed_thread(void *data) {
    thread_data_t *thread_data = (thread_data_t *)data;

    pthread_mutex_lock(&thread_data->mutex);

    for (size_t i = thread_data->offset; i < thread_data->offset + thread_data->message_length; i++) {
        thread_data->image[i] &= ~0x01;
        thread_data->image[i] |= thread_data->message[i - thread_data->offset] & 0x01;
    }

    pthread_mutex_unlock(&thread_data->mutex);

    return NULL;
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input_image> <input_message> <output_image>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input_image_file = fopen(argv[1], "rb");
    if (input_image_file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    FILE *input_message_file = fopen(argv[2], "rb");
    if (input_message_file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    FILE *output_image_file = fopen(argv[3], "wb");
    if (output_image_file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    uint8_t image[IMAGE_WIDTH * IMAGE_HEIGHT];
    if (fread(image, 1, sizeof(image), input_image_file) != sizeof(image)) {
        perror("fread");
        return EXIT_FAILURE;
    }

    fseek(input_message_file, 0, SEEK_END);
    size_t message_length = ftell(input_message_file);
    rewind(input_message_file);

    uint8_t message[message_length];
    if (fread(message, 1, message_length, input_message_file) != message_length) {
        perror("fread");
        return EXIT_FAILURE;
    }

    pthread_t threads[8];
    thread_data_t thread_data[8];

    for (int i = 0; i < 8; i++) {
        thread_data[i].image = image;
        thread_data[i].message = message;
        thread_data[i].message_length = message_length;
        thread_data[i].offset = i * message_length / 8;
        pthread_mutex_init(&thread_data[i].mutex, NULL);
        pthread_create(&threads[i], NULL, embed_thread, &thread_data[i]);
    }

    for (int i = 0; i < 8; i++) {
        pthread_join(threads[i], NULL);
    }

    if (fwrite(image, 1, sizeof(image), output_image_file) != sizeof(image)) {
        perror("fwrite");
        return EXIT_FAILURE;
    }

    fclose(input_image_file);
    fclose(input_message_file);
    fclose(output_image_file);

    return EXIT_SUCCESS;
}