//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1024
#define PI 3.14159265358979323846

typedef struct {
    float* data;
    int size;
} Signal;

void generate_signal(Signal* signal, int type) {
    float freq = 440;
    float amp = 1;
    float phase = 0;

    switch(type) {
        case 1: // Sine wave
            for(int i=0; i<signal->size; i++) {
                signal->data[i] = amp * sin(2 * PI * freq * i / signal->size + phase);
            }
            break;
        case 2: // Square wave
            for(int i=0; i<signal->size/2; i++) {
                signal->data[i] = amp;
            }
            for(int i=signal->size/2; i<signal->size; i++) {
                signal->data[i] = -amp;
            }
            break;
        case 3: // Triangle wave
            for(int i=0; i<signal->size; i++) {
                signal->data[i] = amp * (1 - abs(2*i - signal->size) / signal->size);
            }
            break;
        default:
            printf("Invalid signal type\n");
            exit(1);
    }
}

void apply_filter(Signal* signal, Signal* filter, Signal* output) {
    int M = signal->size;
    int N = filter->size;
    int L = M - N + 1;

    for(int i=0; i<L; i++) {
        float sum = 0;
        for(int j=0; j<N; j++) {
            sum += signal->data[i+j] * filter->data[j];
        }
        output->data[i] = sum;
    }
}

void print_signal(Signal* signal) {
    for(int i=0; i<signal->size; i++) {
        printf("%f ", signal->data[i]);
    }
    printf("\n");
}

int main() {
    Signal signal, filter, output;

    signal.data = (float*)malloc(MAX_SIZE * sizeof(float));
    signal.size = MAX_SIZE;

    filter.data = (float*)malloc(MAX_SIZE * sizeof(float));
    filter.size = MAX_SIZE;

    output.data = (float*)malloc(MAX_SIZE * sizeof(float));
    output.size = MAX_SIZE;

    generate_signal(&signal, 1);
    generate_signal(&filter, 1);

    apply_filter(&signal, &filter, &output);

    printf("Original signal:\n");
    print_signal(&signal);

    printf("Filtered signal:\n");
    print_signal(&output);

    free(signal.data);
    free(filter.data);
    free(output.data);

    return 0;
}