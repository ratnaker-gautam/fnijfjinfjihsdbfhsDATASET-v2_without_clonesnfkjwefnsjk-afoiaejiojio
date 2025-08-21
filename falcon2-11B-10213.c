//Falcon2-11B DATASET v1.0 Category: Digital Watermarking ; Style: introspective
#include <stdio.h>

// Define a function to apply digital watermarking
void apply_watermarking(char* input_string, char* watermark) {
    // Convert input string to lowercase
    char* lower_input_string = (char*)malloc(strlen(input_string) * sizeof(char));
    for (int i = 0; i < strlen(input_string); i++) {
        lower_input_string[i] = input_string[i];
    }
    
    // Convert watermark to lowercase
    char* lower_watermark = (char*)malloc(strlen(watermark) * sizeof(char));
    for (int i = 0; i < strlen(watermark); i++) {
        lower_watermark[i] = watermark[i];
    }
    
    // Calculate the length of the input string
    int input_length = strlen(lower_input_string);
    
    // Calculate the length of the watermark
    int watermark_length = strlen(lower_watermark);
    
    // Check if the watermark is shorter than the input string
    if (watermark_length < input_length) {
        // If so, repeat the watermark until it is as long as the input string
        for (int i = 0; i < input_length - watermark_length; i++) {
            lower_input_string[i + watermark_length] = lower_watermark[i % watermark_length];
        }
    } else {
        // If the watermark is longer than the input string, add the watermark to the end of the input string
        for (int i = 0; i < watermark_length - input_length; i++) {
            lower_input_string[i + input_length] = lower_watermark[i];
        }
    }
    
    // Print the modified string
    printf("Modified string: %s\n", lower_input_string);
    
    // Free memory
    free(lower_input_string);
    free(lower_watermark);
}

// Define a function to detect a digital watermark
int detect_watermark(char* input_string, char* watermark) {
    // Convert input string to lowercase
    char* lower_input_string = (char*)malloc(strlen(input_string) * sizeof(char));
    for (int i = 0; i < strlen(input_string); i++) {
        lower_input_string[i] = input_string[i];
    }
    
    // Convert watermark to lowercase
    char* lower_watermark = (char*)malloc(strlen(watermark) * sizeof(char));
    for (int i = 0; i < strlen(watermark); i++) {
        lower_watermark[i] = watermark[i];
    }
    
    // Check if the watermark is present in the input string
    int found = 0;
    for (int i = 0; i < strlen(lower_input_string) - strlen(lower_watermark); i++) {
        if (strcmp(lower_input_string + i, lower_watermark) == 0) {
            found = 1;
            break;
        }
    }
    
    // Print the result
    if (found == 1) {
        printf("Watermark detected.\n");
    } else {
        printf("Watermark not detected.\n");
    }
    
    // Free memory
    free(lower_input_string);
    free(lower_watermark);
    return found;
}

int main() {
    char* input_string = "This is a sample input string.";
    char* watermark = "This is the watermark.";
    
    apply_watermarking(input_string, watermark);
    detect_watermark(input_string, watermark);
    
    return 0;
}