//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <unistd.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024
#define FREQUENCY 440.0  // Frequency of the sine wave in Hz

typedef struct {
    double *buffer;
    int start;
    int end;
    int id;
} ThreadData;

void* generate_signal(void* arg) {
    ThreadData *data = (ThreadData*) arg;
    for (int i = data->start; i < data->end; i++) {
        data->buffer[i] = sin(2.0 * M_PI * FREQUENCY * i / SAMPLE_RATE);
    }
    return NULL;
}

void perform_dsp(double* signal, int size) {
    // Simple normalization DSP operation
    double max_val = 0.0;
    for (int i = 0; i < size; i++) {
        if (fabs(signal[i]) > max_val) {
            max_val = fabs(signal[i]);
        }
    }
    
    if (max_val > 0) {
        for (int i = 0; i < size; i++) {
            signal[i] /= max_val;  // Normalize to -1 to 1
        }
    }
}

void save_to_wav(const char* filename, const double* signal, int size) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Could not open file for writing");
        exit(EXIT_FAILURE);
    }
    
    // Write WAV header
    fwrite("RIFF", 4, 1, file);
    int chunk_size = 36 + size * sizeof(short);
    fwrite(&chunk_size, 4, 1, file);
    fwrite("WAVE", 4, 1, file);
    fwrite("fmt ", 4, 1, file);
    int subchunk1_size = 16;
    fwrite(&subchunk1_size, 4, 1, file);
    short audio_format = 1;
    fwrite(&audio_format, 2, 1, file);
    short num_channels = 1;  // Mono audio
    fwrite(&num_channels, 2, 1, file);
    fwrite(&(int){SAMPLE_RATE}, 4, 1, file);
    fwrite(&(int){SAMPLE_RATE * sizeof(short)}, 4, 1, file);
    short block_align = sizeof(short);
    fwrite(&block_align, 2, 1, file);
    short bits_per_sample = 16;
    fwrite(&bits_per_sample, 2, 1, file);
    fwrite("data", 4, 1, file);
    int subchunk2_size = size * sizeof(short);
    fwrite(&subchunk2_size, 4, 1, file);
    
    // Write signal data
    for (int i = 0; i < size; i++) {
        short sample = (short)(signal[i] * 32767);  // Convert to 16-bit PCM
        fwrite(&sample, sizeof(short), 1, file);
    }
    
    fclose(file);
}

int main() {
    double *signal = (double *)malloc(BUFFER_SIZE * sizeof(double));
    if (!signal) {
        perror("Failed to allocate memory for signal");
        return EXIT_FAILURE;
    }

    pthread_t threads[4];
    ThreadData thread_data[4];
    int samples_per_thread = BUFFER_SIZE / 4;

    // Create threads to generate the signal
    for (int i = 0; i < 4; i++) {
        thread_data[i].buffer = signal;
        thread_data[i].start = i * samples_per_thread;
        thread_data[i].end = (i + 1) * samples_per_thread;
        thread_data[i].id = i;
        pthread_create(&threads[i], NULL, generate_signal, &thread_data[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    // Perform digital signal processing (normalize)
    perform_dsp(signal, BUFFER_SIZE);

    // Save the generated signal to a WAV file
    save_to_wav("output.wav", signal, BUFFER_SIZE);

    free(signal);
    printf("Signal generated and saved to output.wav\n");

    return 0;
}