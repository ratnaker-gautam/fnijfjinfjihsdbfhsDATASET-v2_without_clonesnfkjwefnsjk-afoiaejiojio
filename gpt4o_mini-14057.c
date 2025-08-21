//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define BUFFER_SIZE 4096  // Size of the audio buffer for processing
#define GAIN 2.0          // Gain factor for volume adjustment (2.0 = double volume)

void process_audio(const char *input_filename, const char *output_filename) {
    // Open input file in binary mode for reading
    FILE *input_file = fopen(input_filename, "rb");
    if (!input_file) {
        fprintf(stderr, "Error opening input file: %s\n", input_filename);
        exit(EXIT_FAILURE);
    }

    // Open output file in binary mode for writing
    FILE *output_file = fopen(output_filename, "wb");
    if (!output_file) {
        fclose(input_file);
        fprintf(stderr, "Error opening output file: %s\n", output_filename);
        exit(EXIT_FAILURE);
    }

    // Buffer for reading audio samples
    int16_t buffer[BUFFER_SIZE];
    size_t samples_read;

    // Read samples from input file, process and write to output file
    while ((samples_read = fread(buffer, sizeof(int16_t), BUFFER_SIZE, input_file)) > 0) {
        for (size_t i = 0; i < samples_read; i++) {
            // Apply gain (volume adjustment)
            int32_t adjusted_sample = buffer[i] * GAIN;

            // Clamp the value to prevent overflow
            if (adjusted_sample > INT16_MAX) {
                buffer[i] = INT16_MAX;
            } else if (adjusted_sample < INT16_MIN) {
                buffer[i] = INT16_MIN;
            } else {
                buffer[i] = (int16_t)adjusted_sample;
            }
        }
        // Write processed samples to output file
        fwrite(buffer, sizeof(int16_t), samples_read, output_file);
    }

    // Close files
    fclose(input_file);
    fclose(output_file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_audio_file> <output_audio_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *input_filename = argv[1];
    const char *output_filename = argv[2];

    process_audio(input_filename, output_filename);

    printf("Audio processing completed. Output file: %s\n", output_filename);
    return 0;
}