//Falcon2-11B DATASET v1.0 Category: Digital Watermarking ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_DIGITS 100

// Function to add a watermark to a given string
void addWatermark(char *original, char *watermark) {
    int i, j, k;
    char *p;
    int len1 = strlen(original);
    int len2 = strlen(watermark);
    char *p1 = original;
    char *p2 = watermark;
    
    // Convert watermark to ASCII values
    for (i = 0; i < len2; i++) {
        p2[i] = (p2[i] - '0') * 2;
    }
    
    // Add watermark to original string
    for (i = 0; i < len2; i++) {
        for (j = 0; j < len1; j++) {
            if (original[j] == p2[i]) {
                for (k = 0; k < MAX_DIGITS; k++) {
                    p1[j + k] = '0' + p2[i + k];
                }
                break;
            }
        }
    }
    
    // Print the modified string
    printf("%s", original);
}

// Function to remove the watermark from a given string
void removeWatermark(char *original, char *watermark) {
    int i, j, k;
    char *p;
    int len1 = strlen(original);
    int len2 = strlen(watermark);
    char *p1 = original;
    char *p2 = watermark;
    
    // Convert watermark to ASCII values
    for (i = 0; i < len2; i++) {
        p2[i] = (p2[i] - '0') * 2;
    }
    
    // Remove watermark from original string
    for (i = 0; i < len2; i++) {
        for (j = 0; j < len1; j++) {
            if (original[j] == p2[i]) {
                for (k = 0; k < MAX_DIGITS; k++) {
                    p1[j + k] = '0' + p2[i + k];
                }
                break;
            }
        }
    }
    
    // Print the modified string
    printf("%s", original);
}

// Main function
int main() {
    char original[MAX_DIGITS];
    char watermark[MAX_DIGITS];
    
    printf("Enter the original string: ");
    fgets(original, MAX_DIGITS, stdin);
    
    // Add watermark to original string
    printf("Enter the watermark: ");
    fgets(watermark, MAX_DIGITS, stdin);
    addWatermark(original, watermark);
    
    // Remove watermark from original string
    printf("Enter the watermark: ");
    fgets(watermark, MAX_DIGITS, stdin);
    removeWatermark(original, watermark);
    
    return 0;
}