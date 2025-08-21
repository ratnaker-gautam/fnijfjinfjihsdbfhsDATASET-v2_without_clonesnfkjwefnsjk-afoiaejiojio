//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAX_AUDIO_DATA 44100 // Maximum data points for one second of audio at 44.1kHz

typedef struct {
    char riff[4];
    uint32_t overall_size;
    char wave[4];
    char fmt[4];
    uint32_t fmt_length;
    uint16_t format_type;
    uint16_t channels;
    uint32_t sample_rate;
    uint32_t byte_rate;
    uint16_t block_align;
    uint16_t bits_per_sample;
} WAVHeader;

void apply_reverb(int16_t *audio_data, int num_samples, float reverb_factor) {
    int16_t *temp_data = malloc(num_samples * sizeof(int16_t));
    if (!temp_data) {
        fprintf(stderr, "Error allocating memory for temp_data.\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < num_samples; i++) {
        temp_data[i] = audio_data[i];
        if (i >= 441) {
            // Adding simple reverb effect
            temp_data[i] += (int16_t)(reverb_factor * temp_data[i - 441]);
        }
        // Clipping to prevent overflow
        if (temp_data[i] > 32767) {
            temp_data[i] = 32767;
        } else if (temp_data[i] < -32768) {
            temp_data[i] = -32768;
        }
    }

    memcpy(audio_data, temp_data, num_samples * sizeof(int16_t));
    free(temp_data);
}

void read_wav(const char *filename, WAVHeader *header, int16_t *audio_data, int *data_size) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        exit(EXIT_FAILURE);
    }

    fread(header, sizeof(WAVHeader), 1, file);
    *data_size = (header->overall_size - sizeof(WAVHeader) + sizeof(int16_t)) / sizeof(int16_t);
    fread(audio_data, sizeof(int16_t), *data_size, file);
    fclose(file);
}

void write_wav(const char *filename, WAVHeader header, int16_t *audio_data, int data_size) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Could not open file %s for writing.\n", filename);
        exit(EXIT_FAILURE);
    }

    fwrite(&header, sizeof(WAVHeader), 1, file);
    fwrite(audio_data, sizeof(int16_t), data_size, file);
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input.wav> <output.wav> <reverb_factor>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *input_filename = argv[1];
    const char *output_filename = argv[2];
    float reverb_factor = strtof(argv[3], NULL);

    WAVHeader header;
    int16_t audio_data[MAX_AUDIO_DATA];
    int data_size;

    printf("Surprisingly reading WAV file: %s...\n", input_filename);
    read_wav(input_filename, &header, audio_data, &data_size);
    printf("WAV file read successfully: %d samples found.\n", data_size);

    printf("Applying reverb with factor: %f...\n", reverb_factor);
    apply_reverb(audio_data, data_size, reverb_factor);
    printf("Reverb applied successfully!\n");

    printf("Surprisingly writing WAV file: %s...\n", output_filename);
    write_wav(output_filename, header, audio_data, data_size);
    printf("WAV file written successfully. You can find it at: %s\n", output_filename);

    return EXIT_SUCCESS;
}