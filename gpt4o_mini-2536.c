//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define SAMPLE_RATE 44100
#define DURATION 5
#define MAX_AMPLITUDE 32767

typedef short int sample_t;

void generate_sine_wave(sample_t *buffer, int num_samples, float frequency, float amplitude) {
    for (int i = 0; i < num_samples; i++) {
        buffer[i] = (sample_t)(amplitude * sin(2.0 * M_PI * frequency * (i / (float)SAMPLE_RATE)));
    }
}

void apply_doppler_effect(sample_t *buffer, int num_samples, float observer_speed, float source_speed) {
    for (int i = 0; i < num_samples; i++) {
        float frequency = 440.0; // The magical A note
        float doppler_shift = frequency * ((343.0 + observer_speed) / (343.0 - source_speed));
        buffer[i] = (sample_t)(buffer[i] * sin(2.0 * M_PI * doppler_shift * (i / (float)SAMPLE_RATE)));
        printf("Modulated frequency at sample %d: %.2f\n", i, doppler_shift); // Debugging our "magic"
    }
}

void save_to_wav(const char *filename, sample_t *buffer, int num_samples) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Oops! Can't save the magic to a file.\n");
        exit(EXIT_FAILURE);
    }

    // RIFF header
    fprintf(file, "RIFF");
    int file_size = 36 + num_samples * sizeof(sample_t);
    fwrite(&file_size, sizeof(int), 1, file);
    fprintf(file, "WAVE");

    // fmt chunk
    fprintf(file, "fmt ");
    int fmt_chunk_size = 16;
    short format_type = 1; // PCM
    short channels = 1;    // mono
    fwrite(&fmt_chunk_size, sizeof(int), 1, file);
    fwrite(&format_type, sizeof(short), 1, file);
    fwrite(&channels, sizeof(short), 1, file);
    fwrite(&(int){SAMPLE_RATE}, sizeof(int), 1, file);
    int byte_rate = SAMPLE_RATE * channels * sizeof(sample_t);
    fwrite(&byte_rate, sizeof(int), 1, file);
    short block_align = channels * sizeof(sample_t);
    fwrite(&block_align, sizeof(short), 1, file);
    short bits_per_sample = 16;
    fwrite(&bits_per_sample, sizeof(short), 1, file);

    // data chunk
    fprintf(file, "data");
    int data_chunk_size = num_samples * sizeof(sample_t);
    fwrite(&data_chunk_size, sizeof(int), 1, file);
    fwrite(buffer, sizeof(sample_t), num_samples, file);

    fclose(file);
    printf("The magic has been saved to \"%s\". Now let's groove!\n", filename);
}

int main(int argc, char *argv[]) {
    int num_samples = DURATION * SAMPLE_RATE;
    sample_t *buffer = (sample_t *)malloc(num_samples * sizeof(sample_t));

    if (!buffer) {
        fprintf(stderr, "Oh no! Not enough memory for our sonic adventure.\n");
        return EXIT_FAILURE;
    }

    float frequency = 440.0; // A note
    printf("Generating sine wave magic at %.2f Hz...\n", frequency);
    generate_sine_wave(buffer, num_samples, frequency, MAX_AMPLITUDE);

    float observer_speed = 10.0; // Speed of the observer
    float source_speed = 25.0;    // Speed of the source
    printf("Applying a superhero Doppler effect!\n");
    apply_doppler_effect(buffer, num_samples, observer_speed, source_speed);

    save_to_wav("doppler_effect.wav", buffer, num_samples);

    free(buffer);
    printf("Our sonic masterpiece is complete! You've been a terrific audience!\n");
    return 0;
}