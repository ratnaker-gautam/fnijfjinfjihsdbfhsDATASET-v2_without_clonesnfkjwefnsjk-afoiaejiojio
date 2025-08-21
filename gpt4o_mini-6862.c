//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MARKER "WATERMARK" // Example watermark
#define MARKER_LENGTH (strlen(MARKER))
#define MAX_MESSAGE_LENGTH 256 // Maximum characters in the message

// Function to embed the watermark in a simple way
void embed_watermark(uint8_t* data, size_t data_size) {
    // Ensure that the data size can accommodate the watermark
    if (data_size < MARKER_LENGTH) {
        printf("Data size is too small to hold the watermark.\n");
        return;
    }

    // Embedding the watermark at the end of the data buffer
    memcpy(data + data_size - MARKER_LENGTH, MARKER, MARKER_LENGTH);
}

// Function to verify if the watermark is present
int verify_watermark(uint8_t* data, size_t data_size) {
    // Check if the watermark exists at the end of the data buffer
    if (data_size < MARKER_LENGTH) {
        return 0; // Watermark not found
    }

    return memcmp(data + data_size - MARKER_LENGTH, MARKER, MARKER_LENGTH) == 0;
}

// Function to generate a random file for demonstration
void generate_random_file(const char* filename, size_t size) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        perror("Failed to create file");
        return;
    }

    uint8_t* buffer = (uint8_t*)malloc(size);
    if (!buffer) {
        perror("Failed to allocate memory");
        fclose(file);
        return;
    }

    for (size_t i = 0; i < size; ++i) {
        buffer[i] = rand() % 256; // Fill the buffer with random bytes
    }

    fwrite(buffer, sizeof(uint8_t), size, file);
    fclose(file);
    free(buffer);
}

// Function to read the content of a file into a buffer
uint8_t* read_file(const char* filename, size_t* out_size) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    *out_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    uint8_t* buffer = (uint8_t*)malloc(*out_size);
    if (!buffer) {
        perror("Failed to allocate memory");
        fclose(file);
        return NULL;
    }

    fread(buffer, sizeof(uint8_t), *out_size, file);
    fclose(file);
    return buffer;
}

// Main function showcasing the digital watermarking process
int main() {
    const char* filename = "random_data.bin";
    const char* watermarked_filename = "watermarked_data.bin";

    // Step 1: Generate a random binary file
    generate_random_file(filename, 1024); // 1KB random binary file

    // Step 2: Read the file into memory
    size_t original_size;
    uint8_t* data = read_file(filename, &original_size);
    if (!data) {
        return 1; // Exit if reading the file failed
    }

    // Step 3: Embed the watermark
    embed_watermark(data, original_size);

    // Step 4: Verify the watermark
    if (verify_watermark(data, original_size)) {
        printf("Watermark successfully embedded and verified.\n");
    } else {
        printf("Watermark verification failed.\n");
    }

    // Step 5: Save the watermarked data into a new file
    FILE* watermarked_file = fopen(watermarked_filename, "wb");
    if (!watermarked_file) {
        perror("Failed to create watermarked file");
        free(data);
        return 1;
    }

    fwrite(data, sizeof(uint8_t), original_size, watermarked_file);
    fclose(watermarked_file);
    free(data);

    // Step 6: Validate the watermark in the newly created file
    uint8_t* validated_data = read_file(watermarked_filename, &original_size);
    if (validated_data && verify_watermark(validated_data, original_size)) {
        printf("Watermark validation passed in the saved file.\n");
    } else {
        printf("Watermark validation failed in the saved file.\n");
    }

    free(validated_data);
    return 0;
}