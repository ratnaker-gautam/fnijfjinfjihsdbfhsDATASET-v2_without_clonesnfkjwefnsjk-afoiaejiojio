//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1000
#define MIN_RUN 3

typedef struct {
    char data[MAX_BUFFER];
    int index;
    int count;
} buffer;

buffer compress_buffer;
char input[7] = { 'I', ' ', 'l', 'o', 'v', 'e', '\0' };
char output[MAX_BUFFER] = { 0 };
int i, j, run_length;

void compress(char *message) {
    memset(&compress_buffer, 0, sizeof(buffer));
    compress_buffer.index = 0;
    for (i = 0; message[i] != '\0'; i++) {
        if (compress_buffer.index > 0 && message[i] == compress_buffer.data[compress_buffer.index - 1]) {
            compress_buffer.count++;
        } else {
            if (compress_buffer.count > MIN_RUN) {
                sprintf(output + compress_buffer.index, "%d%c", compress_buffer.count, message[i]);
                compress_buffer.index += 1 + (compress_buffer.count > 9 ? 2 : 0);
                compress_buffer.count = 0;
            } else {
                compress_buffer.data[compress_buffer.index++] = message[i];
            }
        }
    }

    if (compress_buffer.count > MIN_RUN) {
        sprintf(output + compress_buffer.index, "%d%c", compress_buffer.count, '\0');
    }
}

void decompress(char *compressed) {
    int index = 0, count;
    while (compressed[index] != '\0') {
        if (sscanf(compressed + index, "%d%c", &count, &compressed[index + 1]) != EOF) {
            for (i = 0; i < count; i++) {
                printf("%c", compress_buffer.data[index]);
                index++;
            }
        } else {
            printf("%c", compress_buffer.data[index]);
            index++;
        }
    }
}

int main() {
    char message[10] = { 0 };
    strcpy(message, input);

    compress(message);
    printf("Compressed message: %s\n", output);

    printf("Decompressing message...\n");
    memset(&compress_buffer, 0, sizeof(buffer));
    decompress(output);

    printf("Decompressed message: %s\n", message);

    return 0;
}