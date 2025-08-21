//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI M_PI
#define SAMPLE_RATE 8000
#define NUM_SAMPLES 1024
#define FILTER_ORDER 4
#define CUTOFF_FREQ 1000

typedef struct {
    float b[FILTER_ORDER + 1];
    float a[FILTER_ORDER + 1];
} butterworth_filter;

void butterworth_filter_init(butterworth_filter *bf, float cutoff_freq, float sample_rate) {
    float wn = 2.0 * PI * cutoff_freq / sample_rate;
    float k = tan(PI * wn / 2.0);

    bf->a[0] = 1.0;
    bf->b[0] = 1.0;

    for (int i = 1; i <= FILTER_ORDER; i++) {
        bf->b[i] = (sin(i * PI * wn) / (2.0 * i)) * k;
        bf->a[i] = (1.0 - (sin(i * PI * wn) / (2.0 * i))) * bf->a[i - 1] + bf->b[i] * bf->b[i - 1];
    }
}

void butterworth_filter_process(const float input, butterworth_filter *bf, float *output) {
    float temp = (bf->a[FILTER_ORDER] * input) + bf->b[FILTER_ORDER];

    for (int i = FILTER_ORDER - 1; i > 0; i--) {
        temp = (bf->a[i] * input) + temp + bf->b[i] * *output;
        *output = temp;
    }

    *output = temp;
}

int main() {
    int i;
    float sine_values[NUM_SAMPLES];
    float filter_output[NUM_SAMPLES];
    butterworth_filter lp_filter;

    for (i = 0; i < NUM_SAMPLES; i++) {
        sine_values[i] = sin(2.0 * PI * i / NUM_SAMPLES);
    }

    butterworth_filter_init(&lp_filter, CUTOFF_FREQ, SAMPLE_RATE);

    for (i = 0; i < NUM_SAMPLES; i++) {
        butterworth_filter_process(sine_values[i], &lp_filter, &filter_output[i]);
        printf("Sample %d: Sine = %.5f, Filter = %.5f\n", i, sine_values[i], filter_output[i]);
    }

    return 0;
}