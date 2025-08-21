//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define HEADER_SIZE 44

void apply_gain(int16_t *buffer, size_t size, float gain) {
    for (size_t i = 0; i < size; i++) {
        int32_t temp = (int32_t)(buffer[i] * gain);
        if (temp > INT16_MAX) {
            buffer[i] = INT16_MAX;
        } else if (temp < INT16_MIN) {
            buffer[i] = INT16_MIN;
        } else {
            buffer[i] = (int16_t)temp;
        }
    }
}

void process_wav(const char *input_file, const char *output_file, float gain) {
    FILE *in = fopen(input_file, "rb");
    if (!in) {
        perror("Failed to open input file");
        exit(EXIT_FAILURE);
    }

    uint8_t header[HEADER_SIZE];
    if (fread(header, sizeof(uint8_t), HEADER_SIZE, in) != HEADER_SIZE) {
        perror("Failed to read WAV header");
        fclose(in);
        exit(EXIT_FAILURE);
    }

    int32_t num_samples = (header[40] | header[41] << 8 | header[42] << 16 | header[43] << 24) / sizeof(int16_t);

    int16_t *buffer = malloc(num_samples * sizeof(int16_t));
    if (!buffer) {
        perror("Memory allocation failed");
        fclose(in);
        exit(EXIT_FAILURE);
    }

    if (fread(buffer, sizeof(int16_t), num_samples, in) != num_samples) {
        perror("Failed to read audio data");
        free(buffer);
        fclose(in);
        exit(EXIT_FAILURE);
    }
    fclose(in);

    apply_gain(buffer, num_samples, gain);

    FILE *out = fopen(output_file, "wb");
    if (!out) {
        perror("Failed to open output file");
        free(buffer);
        exit(EXIT_FAILURE);
    }

    fwrite(header, sizeof(uint8_t), HEADER_SIZE, out);
    fwrite(buffer, sizeof(int16_t), num_samples, out);
    fclose(out);

    free(buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input.wav> <output.wav> <gain>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    float gain = strtof(argv[3], NULL);
    if (gain < 0.0f) {
        fprintf(stderr, "Gain must be non-negative\n");
        return EXIT_FAILURE;
    }

    process_wav(argv[1], argv[2], gain);
    printf("Processed '%s' with gain %.2f and saved to '%s'\n", argv[1], gain, argv[2]);
    return EXIT_SUCCESS;
}