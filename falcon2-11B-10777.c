//Falcon2-11B DATASET v1.0 Category: Digital Watermarking ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024

int main() {
    char buffer[BUFFER_SIZE];
    FILE* file = fopen("watermarked_file.txt", "r");
    if (file == NULL) {
        printf("Failed to open file for reading\n");
        return 1;
    }
    
    FILE* watermark_file = fopen("watermark.txt", "r");
    if (watermark_file == NULL) {
        printf("Failed to open watermark file for reading\n");
        fclose(file);
        return 1;
    }
    
    int watermark_length = 0;
    while (fgets(buffer, BUFFER_SIZE, watermark_file)!= NULL) {
        watermark_length++;
    }
    fclose(watermark_file);
    
    char* watermark = (char*) malloc(watermark_length + 1);
    watermark_file = fopen("watermark.txt", "r");
    if (watermark_file == NULL) {
        printf("Failed to open watermark file for reading\n");
        free(watermark);
        fclose(file);
        return 1;
    }
    int i = 0;
    while (fgets(buffer, BUFFER_SIZE, watermark_file)!= NULL) {
        watermark[i++] = buffer[0];
    }
    watermark[i] = '\0';
    fclose(watermark_file);
    
    int watermark_index = 0;
    while (fgets(buffer, BUFFER_SIZE, file)!= NULL) {
        int match = 0;
        for (int i = 0; i < BUFFER_SIZE; i++) {
            if (buffer[i] == watermark[watermark_index]) {
                match++;
                watermark_index++;
                if (watermark_index == watermark_length) {
                    break;
                }
            }
        }
        if (match == watermark_length) {
            printf("Watermark found at index %d\n", watermark_index);
        }
    }
    
    fclose(file);
    free(watermark);
    return 0;
}