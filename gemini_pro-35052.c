//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// A digital signal processing function to brighten your day!
int main() {
    // Let's create a sunny signal!
    double signal[100];
    for (int i = 0; i < 100; i++) {
        signal[i] = sin(2*M_PI*i/100) + 0.5; // A cheerful sine wave with a smile!
    }
    
    // Let's apply a joyful filter to spread happiness!
    double filter[10] = {0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0};
    double filtered_signal[100];
    for (int i = 0; i < 100; i++) {
        filtered_signal[i] = 0;
        for (int j = 0; j < 10; j++) {
            filtered_signal[i] += signal[i-j] * filter[j];
        }
    }
    
    // Let's print the happy signal!
    printf("The sunny signal:\n");
    for (int i = 0; i < 100; i++) {
        printf("%.2f ", signal[i]);
    }
    printf("\n\n");
    
    // Let's print the ecstatic filtered signal!
    printf("The joyful filtered signal:\n");
    for (int i = 0; i < 100; i++) {
        printf("%.2f ", filtered_signal[i]);
    }
    printf("\n\n");
    
    // Let's add some extra cheer!
    for (int i = 0; i < 100; i++) {
        signal[i] += filtered_signal[i];
    }
    
    // Let's print the dazzling signal!
    printf("The radiant final signal:\n");
    for (int i = 0; i < 100; i++) {
        printf("%.2f ", signal[i]);
    }
    printf("\n\n");
    
    // Spread the joy!
    return 0;
}