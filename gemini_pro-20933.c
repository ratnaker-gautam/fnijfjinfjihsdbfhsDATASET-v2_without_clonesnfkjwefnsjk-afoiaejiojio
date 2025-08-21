//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: Ada Lovelace
#include <stdlib.h>
    #include <string.h>
    #include <math.h>
    #include <stdio.h>

    // The following function embeds a watermark into an image. The watermark is a binary string that is encoded into the least significant bits of the image's pixels. The function takes as input the image to be watermarked, the watermark to be embedded, and the strength of the watermark. The strength of the watermark determines how visible it will be in the watermarked image.
    
    void embed_watermark(unsigned char *image, char *watermark, int strength) {
        int image_size = strlen(image);
        int watermark_size = strlen(watermark);
        
        // Check if the watermark is too large for the image.
        if (watermark_size > image_size) {
            fprintf(stderr, "Error: Watermark is too large for the image.\n");
            exit(1);
        }
        
        // Embed the watermark into the image.
        for (int i = 0; i < watermark_size; i++) {
            // Get the least significant bit of the current pixel.
            int lsb = image[i] & 1;
            
            // Set the least significant bit of the current pixel to the current bit of the watermark.
            image[i] = (image[i] & ~1) | (watermark[i] & 1);
            
            // If the strength of the watermark is greater than 1, then also set the second least significant bit of the current pixel to the current bit of the watermark.
            if (strength > 1) {
                image[i] = (image[i] & ~2) | ((watermark[i] >> 1) & 2);
            }
        }
    }
    
    // The following function extracts a watermark from an image. The watermark is a binary string that is encoded into the least significant bits of the image's pixels. The function takes as input the watermarked image and the strength of the watermark. The strength of the watermark determines how visible it will be in the watermarked image.
    
    char *extract_watermark(unsigned char *image, int strength) {
        int image_size = strlen(image);
        
        // Create a buffer to store the extracted watermark.
        char *watermark = malloc(image_size + 1);
        
        // Extract the watermark from the image.
        for (int i = 0; i < image_size; i++) {
            // Get the least significant bit of the current pixel.
            int lsb = image[i] & 1;
            
            // Append the least significant bit of the current pixel to the watermark.
            watermark[i] = lsb;
            
            // If the strength of the watermark is greater than 1, then also append the second least significant bit of the current pixel to the watermark.
            if (strength > 1) {
                watermark[i] |= ((image[i] >> 1) & 2);
            }
        }
        
        // Terminate the watermark with a null character.
        watermark[image_size] = '\0';
    
        return watermark;
    }
    
    // The following function tests the embed_watermark() and extract_watermark() functions.
    
    int main() {
        // Create an image.
        unsigned char image[] = "This is an image.";
    
        // Create a watermark.
        char *watermark = "This is a watermark.";
    
        // Embed the watermark into the image.
        embed_watermark(image, watermark, 2);
    
        // Extract the watermark from the watermarked image.
        char *extracted_watermark = extract_watermark(image, 2);
    
        // Print the extracted watermark.
        printf("%s\n", extracted_watermark);
    
        return 0;
    }