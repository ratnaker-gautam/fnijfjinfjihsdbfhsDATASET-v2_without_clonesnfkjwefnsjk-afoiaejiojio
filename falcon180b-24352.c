//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

typedef struct {
    unsigned char buffer[MAX_BUFFER_SIZE];
    int index;
} buffer_t;

void init_buffer(buffer_t *buffer) {
    buffer->index = 0;
    memset(buffer->buffer, 0, MAX_BUFFER_SIZE);
}

void write_buffer(buffer_t *buffer, const char *data, int length) {
    int i;
    for (i = 0; i < length; i++) {
        buffer->buffer[buffer->index++] = data[i];
    }
}

int read_buffer(buffer_t *buffer, char *data, int length) {
    int i;
    int bytes_read = 0;
    while (bytes_read < length && buffer->index > 0) {
        data[bytes_read++] = buffer->buffer[--(buffer->index)];
    }
    return bytes_read;
}

void encrypt(buffer_t *buffer, const char *key) {
    int i;
    for (i = 0; i < buffer->index; i++) {
        buffer->buffer[i] ^= key[i % strlen(key)];
    }
}

void decrypt(buffer_t *buffer, const char *key) {
    int i;
    for (i = 0; i < buffer->index; i++) {
        buffer->buffer[i] ^= key[i % strlen(key)];
    }
}

int main() {
    buffer_t input_buffer;
    buffer_t output_buffer;

    init_buffer(&input_buffer);
    init_buffer(&output_buffer);

    char *input_data = "This is a secret message!";
    int input_length = strlen(input_data);

    write_buffer(&input_buffer, input_data, input_length);

    char *key = "mysecretkey";
    int key_length = strlen(key);

    encrypt(&input_buffer, key);

    int bytes_read = read_buffer(&input_buffer, output_buffer.buffer, input_length);

    output_buffer.buffer[bytes_read] = '\0';

    printf("Encrypted message: %s\n", output_buffer.buffer);

    decrypt(&output_buffer, key);

    bytes_read = read_buffer(&output_buffer, output_buffer.buffer, input_length);

    output_buffer.buffer[bytes_read] = '\0';

    printf("Decrypted message: %s\n", output_buffer.buffer);

    return 0;
}