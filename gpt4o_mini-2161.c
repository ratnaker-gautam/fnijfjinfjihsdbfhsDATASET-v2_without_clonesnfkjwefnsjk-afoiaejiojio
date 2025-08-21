//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL2/SDL.h>

#define SAMPLE_RATE 44100
#define DURATION 2 // in seconds
#define NOISE_LEVEL 0.1
#define FILTER_SIZE 5

void generateSineWave(float* buffer, int size, float frequency) {
    for (int i = 0; i < size; i++) {
        buffer[i] = sin(2 * M_PI * frequency * (float)i / SAMPLE_RATE);
    }
}

void addNoise(float* buffer, int size) {
    for (int i = 0; i < size; i++) {
        buffer[i] += ((float)rand() / RAND_MAX) * 2 * NOISE_LEVEL - NOISE_LEVEL;
    }
}

void movingAverageFilter(float* input, float* output, int size) {
    for (int i = 0; i < size; i++) {
        float sum = 0.0f;
        int count = 0;
        for (int j = -FILTER_SIZE / 2; j <= FILTER_SIZE / 2; j++) {
            if (i + j >= 0 && i + j < size) {
                sum += input[i + j];
                count++;
            }
        }
        output[i] = sum / count;
    }
}

void plotWaveform(SDL_Renderer* renderer, float* buffer, int size) {
    int width = 800, height = 400;
    float scaleX = (float)width / (float)size;
    float scaleY = height / 2.0f;

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);  // Red for original signal
    for (int i = 1; i < size; i++) {
        SDL_RenderDrawLine(renderer, (i - 1) * scaleX, height / 2 - buffer[i - 1] * scaleY,
                           i * scaleX, height / 2 - buffer[i] * scaleY);
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);  // Blue for filtered signal
    for (int i = 1; i < size; i++) {
        SDL_RenderDrawLine(renderer, (i - 1) * scaleX, height / 2 - (buffer[i - 1] + NOISE_LEVEL) * scaleY,
                           i * scaleX, height / 2 - (buffer[i] + NOISE_LEVEL) * scaleY);
    }

    SDL_RenderPresent(renderer);
}

int main(int argc, char* argv[]) {
    int totalSamples = SAMPLE_RATE * DURATION;
    float* originalSignal = (float*)malloc(totalSamples * sizeof(float));
    float* noisySignal = (float*)malloc(totalSamples * sizeof(float));
    float* filteredSignal = (float*)malloc(totalSamples * sizeof(float));

    generateSineWave(originalSignal, totalSamples, 5.0); // Sine wave at 5 Hz
    addNoise(originalSignal, totalSamples);
    
    movingAverageFilter(originalSignal, filteredSignal, totalSamples);

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("DSP Example",
                                          SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED,
                                          800, 400, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    plotWaveform(renderer, noisySignal, totalSamples);
    
    SDL_Event event;
    int quit = 0;
    while (!quit) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                quit = 1;
            }
        }
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    free(originalSignal);
    free(noisySignal);
    free(filteredSignal);

    return 0;
}