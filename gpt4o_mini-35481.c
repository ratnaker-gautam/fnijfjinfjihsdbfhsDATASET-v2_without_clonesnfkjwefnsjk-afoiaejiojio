//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 4
#define BUFFER_SIZE 100

typedef struct {
    char hexColor[8];  // Store color in #RRGGBB format
    int rgbColor[3];   // Store RGB components
} Color;

Color colorBuffer[BUFFER_SIZE];
int bufferIndex = 0;
pthread_mutex_t mutex;

void *hexToRgb(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        if (bufferIndex <= 0) {
            pthread_mutex_unlock(&mutex);
            break;
        }
        
        Color color = colorBuffer[--bufferIndex];
        pthread_mutex_unlock(&mutex);
        
        if (sscanf(color.hexColor + 1, "%2x%2x%2x", &color.rgbColor[0], &color.rgbColor[1], &color.rgbColor[2]) == 3) {
            printf("Hex: %s => R: %d, G: %d, B: %d\n", color.hexColor, color.rgbColor[0], color.rgbColor[1], color.rgbColor[2]);
        } else {
            printf("Error: Invalid hex color %s\n", color.hexColor);
        }
    }
    return NULL;
}

void *rgbToHex(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        if (bufferIndex <= 0) {
            pthread_mutex_unlock(&mutex);
            break;
        }
        
        Color color = colorBuffer[--bufferIndex];
        pthread_mutex_unlock(&mutex);
        
        sprintf(color.hexColor, "#%02x%02x%02x", color.rgbColor[0], color.rgbColor[1], color.rgbColor[2]);
        printf("RGB: R:%d, G:%d, B:%d => Hex: %s\n", color.rgbColor[0], color.rgbColor[1], color.rgbColor[2], color.hexColor);
    }
    return NULL;
}

void addColor(const char *hexColor) {
    pthread_mutex_lock(&mutex);
    if (bufferIndex < BUFFER_SIZE) {
        snprintf(colorBuffer[bufferIndex++].hexColor, sizeof(colorBuffer[bufferIndex].hexColor), "%s", hexColor);
    } else {
        printf("Buffer full! Cannot add more colors.\n");
    }
    pthread_mutex_unlock(&mutex);
}

void addRgbColor(int r, int g, int b) {
    pthread_mutex_lock(&mutex);
    if (bufferIndex < BUFFER_SIZE) {
        colorBuffer[bufferIndex].rgbColor[0] = r;
        colorBuffer[bufferIndex].rgbColor[1] = g;
        colorBuffer[bufferIndex].rgbColor[2] = b;
        bufferIndex++;
    } else {
        printf("Buffer full! Cannot add more colors.\n");
    }
    pthread_mutex_unlock(&mutex);
}

int main() {
    pthread_t threads[MAX_THREADS];
    pthread_mutex_init(&mutex, NULL);

    addColor("#FF5733");
    addColor("#33FF57");
    addColor("#3357FF");
    addRgbColor(255, 87, 51);
    addRgbColor(51, 255, 87);
    addRgbColor(51, 87, 255);

    for (int i = 0; i < MAX_THREADS / 2; i++) {
        pthread_create(&threads[i], NULL, hexToRgb, NULL);
        pthread_create(&threads[i + MAX_THREADS / 2], NULL, rgbToHex, NULL);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}