//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

// Structure to hold the color data and conversion type
typedef struct {
    char conversionType[10]; // "RGB", "HEX", or "CMYK"
    float colorValues[4]; // Up to 4 values for RGB or CMYK
} ColorData;

// Function to convert RGB to HEX
void* rgbToHex(void* arg) {
    ColorData* data = (ColorData*)arg;
    int r = (int)data->colorValues[0];
    int g = (int)data->colorValues[1];
    int b = (int)data->colorValues[2];
    char hexColor[7];

    snprintf(hexColor, sizeof(hexColor), "%02X%02X%02X", r, g, b);
    printf("RGB (%d, %d, %d) to HEX: #%s\n", r, g, b, hexColor);
    return NULL;
}

// Function to convert HEX to RGB
void* hexToRgb(void* arg) {
    ColorData* data = (ColorData*)arg;
    char hex[7];
    snprintf(hex, sizeof(hex), "%02X%02X%02X", (int)data->colorValues[0], (int)data->colorValues[1], (int)data->colorValues[2]);
    int rgb[3];

    sscanf(hex, "%2X%2X%2X", &rgb[0], &rgb[1], &rgb[2]);
    printf("HEX #%s to RGB: (%d, %d, %d)\n", hex, rgb[0], rgb[1], rgb[2]);
    return NULL;
}

// Function to convert RGB to CMYK
void* rgbToCmyk(void* arg) {
    ColorData* data = (ColorData*)arg;
    float r = data->colorValues[0] / 255.0;
    float g = data->colorValues[1] / 255.0;
    float b = data->colorValues[2] / 255.0;
    float k = 1 - fmaxf(fmaxf(r, g), b);
    float c, m, y;

    if (k < 1) {
        c = (1 - r - k) / (1 - k);
        m = (1 - g - k) / (1 - k);
        y = (1 - b - k) / (1 - k);
    } else {
        c = m = y = 0;
    }
    
    printf("RGB (%f, %f, %f) to CMYK: (%.2f, %.2f, %.2f, %.2f)\n", data->colorValues[0], data->colorValues[1], data->colorValues[2], c, m, y, k);
    return NULL;
}

// Function to convert CMYK to RGB
void* cmykToRgb(void* arg) {
    ColorData* data = (ColorData*)arg;
    float c = data->colorValues[0];
    float m = data->colorValues[1];
    float y = data->colorValues[2];
    float k = data->colorValues[3];

    int r = (int)(255 * (1 - c) * (1 - k));
    int g = (int)(255 * (1 - m) * (1 - k));
    int b = (int)(255 * (1 - y) * (1 - k));

    printf("CMYK (%.2f, %.2f, %.2f, %.2f) to RGB: (%d, %d, %d)\n", c, m, y, k, r, g, b);
    return NULL;
}

// Function to create a thread for color conversion
void convertColor(ColorData* data) {
    pthread_t thread;
    
    if (strcmp(data->conversionType, "RGB") == 0) {
        pthread_create(&thread, NULL, rgbToHex, (void*)data);
    } else if (strcmp(data->conversionType, "HEX") == 0) {
        pthread_create(&thread, NULL, hexToRgb, (void*)data);
    } else if (strcmp(data->conversionType, "CMYK") == 0) {
        pthread_create(&thread, NULL, rgbToCmyk, (void*)data);
    } else if (strcmp(data->conversionType, "RGB_TO_CMYK") == 0) {
        pthread_create(&thread, NULL, rgbToCmyk, (void*)data);
    } else if (strcmp(data->conversionType, "CMYK_TO_RGB") == 0) {
        pthread_create(&thread, NULL, cmykToRgb, (void*)data);
    } else {
        printf("Invalid conversion type!\n");
    }

    pthread_join(thread, NULL);
}

int main() {
    ColorData data1 = {"RGB", {255.0, 0.0, 0.0}};
    ColorData data2 = {"HEX", {0, 255, 0}}; // This should be the yellow color in hex
    ColorData data3 = {"CMYK", {0.0, 0.0, 1.0, 0.0}}; // Pure Blue
    ColorData data4 = {"RGB_TO_CMYK", {255.0, 255.0, 0.0}}; // Yellow
    ColorData data5 = {"CMYK_TO_RGB", {0.0, 0.0, 0.0, 0.0}}; // This should be white

    // Convert colors asynchronously
    convertColor(&data1);
    convertColor(&data2);
    convertColor(&data3);
    convertColor(&data4);
    convertColor(&data5);

    return 0;
}