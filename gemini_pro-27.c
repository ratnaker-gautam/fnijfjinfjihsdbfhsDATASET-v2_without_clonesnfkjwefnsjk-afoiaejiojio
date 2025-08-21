//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: puzzling
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct {
    uint8_t *data;
    size_t len;
} audio_data;

audio_data *read_audio(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("fopen");
        return NULL;
    }

    fseek(fp, 0, SEEK_END);
    size_t len = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    audio_data *data = malloc(sizeof(audio_data));
    if (data == NULL) {
        perror("malloc");
        fclose(fp);
        return NULL;
    }

    data->data = malloc(len);
    if (data->data == NULL) {
        perror("malloc");
        fclose(fp);
        free(data);
        return NULL;
    }

    if (fread(data->data, 1, len, fp) != len) {
        perror("fread");
        fclose(fp);
        free(data->data);
        free(data);
        return NULL;
    }

    data->len = len;

    fclose(fp);

    return data;
}

void write_audio(const char *filename, const audio_data *data) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("fopen");
        return;
    }

    if (fwrite(data->data, 1, data->len, fp) != data->len) {
        perror("fwrite");
        fclose(fp);
        return;
    }

    fclose(fp);
}

void process_audio(audio_data *data) {
    for (size_t i = 0; i < data->len; i++) {
        data->data[i] = 255 - data->data[i];
    }
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    audio_data *data = read_audio(argv[1]);
    if (data == NULL) {
        fprintf(stderr, "Error reading audio file\n");
        return EXIT_FAILURE;
    }

    process_audio(data);

    write_audio(argv[2], data);
    if (data != NULL) {
        free(data->data);
        free(data);
    }

    return EXIT_SUCCESS;
}