//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WATERMARK_SIZE 8
#define WATERMARK_VALUE 0.5

// Function to embed watermark
void embed_watermark(double *signal, int signal_size, int watermark_value) {
    int i,j;
    double watermark_signal[WATERMARK_SIZE] = {0};
    for(i=0;i<WATERMARK_SIZE;i++) {
        watermark_signal[i] = watermark_value;
    }
    for(i=0;i<signal_size;i++) {
        for(j=0;j<WATERMARK_SIZE;j++) {
            signal[i] += watermark_signal[j] * sin(2*M_PI*i*j/signal_size);
        }
    }
}

// Function to extract watermark
int extract_watermark(double *signal, int signal_size) {
    int i,j;
    double watermark_signal[WATERMARK_SIZE] = {0};
    for(i=0;i<WATERMARK_SIZE;i++) {
        watermark_signal[i] = WATERMARK_VALUE;
    }
    double correlation = 0;
    for(i=0;i<signal_size;i++) {
        for(j=0;j<WATERMARK_SIZE;j++) {
            correlation += signal[i] * watermark_signal[j] * cos(2*M_PI*i*j/signal_size);
        }
    }
    if(correlation > 0) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    int i,j;
    double signal[10000] = {0};
    for(i=0;i<10000;i++) {
        signal[i] = sin(2*M_PI*i/10000);
    }
    int watermark_value = 1;
    embed_watermark(signal, 10000, watermark_value);
    for(i=0;i<10000;i++) {
        printf("%f ", signal[i]);
    }
    printf("\n");
    int extracted_watermark = extract_watermark(signal, 10000);
    if(extracted_watermark == 1) {
        printf("Watermark extracted successfully!\n");
    } else {
        printf("Watermark not found!\n");
    }
    return 0;
}