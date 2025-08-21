//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1024
#define WATERMARK_LENGTH 32

void embedWatermark(char *text, const char *watermark) {
    int textLength = strlen(text);
    int watermarkLength = strlen(watermark);
    
    // Check if text is long enough to embed watermark
    if (textLength < watermarkLength) {
        fprintf(stderr, "Error: Text must be longer than the watermark.\n");
        return;
    }

    // Embed watermark in the middle of the text
    int embedPosition = textLength / 2;
    for(int i = 0; i < watermarkLength; i++) {
        text[embedPosition + i] = watermark[i];
    }
}

void extractWatermark(const char *text, char *extractedWatermark) {
    int textLength = strlen(text);
    int watermarkLength = WATERMARK_LENGTH; // assume fixed length for simplicity

    // Extract watermark from the middle of the text
    int extractPosition = textLength / 2;
    strncpy(extractedWatermark, text + extractPosition, watermarkLength);
    extractedWatermark[watermarkLength] = '\0'; // null terminate
}

int main() {
    char text[MAX_TEXT_LENGTH];
    char watermark[WATERMARK_LENGTH];
    char extractedWatermark[WATERMARK_LENGTH + 1]; // +1 for null terminator

    printf("Enter the text (max %d characters): ", MAX_TEXT_LENGTH - 1);
    fgets(text, MAX_TEXT_LENGTH, stdin);
    text[strcspn(text, "\n")] = 0; // Remove newline character

    printf("Enter the watermark (max %d characters): ", WATERMARK_LENGTH - 1);
    fgets(watermark, WATERMARK_LENGTH, stdin);
    watermark[strcspn(watermark, "\n")] = 0; // Remove newline character

    embedWatermark(text, watermark);
    printf("\nText after embedding watermark:\n%s\n", text);

    extractWatermark(text, extractedWatermark);
    printf("Extracted watermark:\n%s\n", extractedWatermark);

    return 0;
}