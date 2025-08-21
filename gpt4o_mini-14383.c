//GPT-4o-mini DATASET v1.0 Category: Image Steganography ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <stdint.h>

typedef struct {
    char *filename;
    char *message;
} SteganographyData;

typedef struct {
    char *filename;
    char *output;
} ExtractData;

#pragma pack(push, 1)
typedef struct {
    uint16_t bfType;
    uint32_t bfSize;
    uint16_t bfReserved1;
    uint16_t bfReserved2;
    uint32_t bfOffBits;
} BITMAPFILEHEADER;

typedef struct {
    uint32_t biSize;
    int32_t  biWidth;
    int32_t  biHeight;
    uint16_t biPlanes;
    uint16_t biBitCount;
    uint32_t biCompression;
    uint32_t biSizeImage;
    int32_t  biXPelsPerMeter;
    int32_t  biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
} BITMAPINFOHEADER;
#pragma pack(pop)

void *hide_message(void *data) {
    SteganographyData *stegoData = (SteganographyData *)data;
    FILE *file = fopen(stegoData->filename, "rb+");
    if (!file) {
        perror("Error opening file");
        return NULL;
    }

    BITMAPFILEHEADER bfh;
    BITMAPINFOHEADER bih;
    fread(&bfh, sizeof(BITMAPFILEHEADER), 1, file);
    fread(&bih, sizeof(BITMAPINFOHEADER), 1, file);

    fseek(file, bfh.bfOffBits, SEEK_SET);
    
    for (size_t i = 0; i < strlen(stegoData->message); i++) {
        uint8_t byte;
        fread(&byte, sizeof(uint8_t), 1, file);
        byte = (byte & 0xFE) | ((stegoData->message[i] >> 7) & 0x01); // Hide 1 bit
        fseek(file, -1, SEEK_CUR);
        fwrite(&byte, sizeof(uint8_t), 1, file);
        fseek(file, 1, SEEK_CUR); // Move to the next byte
    }
    
    fclose(file);
    printf("Message hidden successfully in %s\n", stegoData->filename);
    return NULL;
}

void *extract_message(void *data) {
    ExtractData *extractData = (ExtractData *)data;
    FILE *file = fopen(extractData->filename, "rb");
    if (!file) {
        perror("Error opening file");
        return NULL;
    }

    BITMAPFILEHEADER bfh;
    BITMAPINFOHEADER bih;
    fread(&bfh, sizeof(BITMAPFILEHEADER), 1, file);
    fread(&bih, sizeof(BITMAPINFOHEADER), 1, file);

    fseek(file, bfh.bfOffBits, SEEK_SET);
    
    char *message = (char *)malloc(256);
    memset(message, 0, 256);
    
    for (size_t i = 0; i < 256; i++) {
        uint8_t byte = 0;
        fread(&byte, sizeof(uint8_t), 1, file);
        byte = (byte & 0x01); // Get least significant bit
        message[i] = (message[i] << 1) | byte; // Rebuild character
        if (i > 0 && message[i] == '\0') break; // Null character terminates message
    }
    
    fclose(file);
    printf("Extracted message: %s\n", message);
    free(message);
    return NULL;
}

int main() {
    pthread_t hide_thread, extract_thread;
    
    SteganographyData data = {
        .filename = "input.bmp",
        .message = "Hello, Steganography!"
    };
    
    ExtractData extractData = {
        .filename = "input.bmp",
        .output = NULL
    };
    
    pthread_create(&hide_thread, NULL, hide_message, (void *)&data);
    pthread_join(hide_thread, NULL); // Wait for hiding thread to finish
    
    pthread_create(&extract_thread, NULL, extract_message, (void *)&extractData);
    pthread_join(extract_thread, NULL); // Wait for extraction thread to finish
    
    return 0;
}