//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char *message;
    int len;
} Watermark;

Watermark *create_watermark(const char *message) {
    Watermark *wm = malloc(sizeof(Watermark));
    wm->message = malloc(strlen(message) + 1);
    strcpy(wm->message, message);
    wm->len = strlen(message);
    return wm;
}

void destroy_watermark(Watermark *wm) {
    free(wm->message);
    free(wm);
}

void embed_watermark(const char *input_file, const char *output_file, Watermark *wm) {
    FILE *input = fopen(input_file, "rb");
    FILE *output = fopen(output_file, "wb");
    if (input == NULL || output == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_LEN];
    int i = 0;
    while (fread(buffer, 1, MAX_LEN, input) > 0) {
        for (int j = 0; j < MAX_LEN && i < wm->len; j++) {
            buffer[j] |= (wm->message[i] & 1) << 7;
            i++;
        }
        fwrite(buffer, 1, MAX_LEN, output);
    }

    fclose(input);
    fclose(output);
}

void extract_watermark(const char *input_file) {
    FILE *input = fopen(input_file, "rb");
    if (input == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_LEN];
    char message[MAX_LEN];
    int i = 0;
    while (fread(buffer, 1, MAX_LEN, input) > 0) {
        for (int j = 0; j < MAX_LEN; j++) {
            message[i] |= (buffer[j] >> 7) & 1;
            i++;
        }
    }

    message[i] = '\0';
    printf("Extracted watermark: %s\n", message);

    fclose(input);
}

int main() {
    Watermark *wm = create_watermark("This is a secret message");

    embed_watermark("input.txt", "output.txt", wm);
    extract_watermark("output.txt");

    destroy_watermark(wm);

    return 0;
}