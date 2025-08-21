//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 1024

// Function to embed watermark into a string
void embedWatermark(const char *inputText, const char *watermark, char *outputText) {
    int watermarkLength = strlen(watermark);
    int textLength = strlen(inputText);

    // For the purpose of extraction, we will embed the watermark at a defined position
    for (int i = 0; i < textLength; i++) {
        outputText[i] = inputText[i];

        // Embed watermark at every 10th character
        if ((i + 1) % 10 == 0 && (i / 10) < watermarkLength) {
            outputText[i] = watermark[i / 10];
        }
    }
    outputText[textLength] = '\0'; // Null terminate the string 
}

// Function to extract watermark from a string
void extractWatermark(const char *watermarkedText, char *extractedWatermark, int watermarkLength) {
    int index = 0;

    // Extract characters embedded at the defined positions
    for (int i = 0; watermarkedText[i] != '\0'; i++) {
        if ((i + 1) % 10 == 0 && index < watermarkLength) {
            extractedWatermark[index++] = watermarkedText[i];
        }
    }
    extractedWatermark[index] = '\0'; // Null terminate the extracted watermark
}

int main() {
    // Sample input text and watermark
    const char *inputText = "This is a sample text to demonstrate digital watermarking!";
    const char *watermark = "WATERMARK";
    char outputText[MAX_STRING_LENGTH];
    char extractedWatermark[MAX_STRING_LENGTH];

    printf("Original Text: %s\n", inputText);
    printf("Watermark: %s\n\n", watermark);

    // Embed watermark into the input text
    embedWatermark(inputText, watermark, outputText);
    printf("Watermarked Text: %s\n", outputText);

    // Extract the watermark from the watermarked text
    extractWatermark(outputText, extractedWatermark, strlen(watermark));
    printf("Extracted Watermark: %s\n", extractedWatermark);

    // Verify if the extracted watermark is valid
    if (strcmp(watermark, extractedWatermark) == 0) {
        printf("Watermark extraction successful!\n");
    } else {
        printf("Watermark extraction failed.\n");
    }

    return 0;
}