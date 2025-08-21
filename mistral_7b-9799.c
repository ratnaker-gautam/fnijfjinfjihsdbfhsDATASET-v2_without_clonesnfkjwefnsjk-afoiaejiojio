//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: random
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define PI M_PI

typedef struct {
    double b[3];
    double a[3];
} Filter;

void generateSineWave(double* buffer, int length, double frequency, double amplitude) {
    for (int i = 0; i < length; i++) {
        buffer[i] = amplitude * sin(2 * PI * frequency * i / 1000.0);
    }
}

Filter createFilter(double b0, double b1, double b2, double a1, double a2) {
    Filter filter;
    filter.a[0] = a1;
    filter.a[1] = a2;
    filter.b[0] = b0;
    filter.b[1] = b1;
    filter.b[2] = b2;
    return filter;
}

void processSignal(double input, Filter* filter, double* output) {
    double temp = filter->a[0] * input;
    for (int i = 1; i < 3; i++) {
        temp += filter->a[i] * (*output) - filter->b[i] * input;
        *output = temp;
    }
}

int main() {
    const int length = 1024;
    const double sampleRate = 1000.0;
    double sineBuffer[length];
    double input = 1.0;
    double output = 0.0;
    double cutoffFrequency = 100.0;
    double Q = sqrt(2.0) / 2.0;
    double a = 1.0 / (1.0 + 2.0 * pow(Q, 2) + pow(1.0 - pow(Q, 2), 2));
    double b0 = 2.0 * a * Q;
    double b1 = (1.0 - pow(Q, 2)) * a;

    Filter filter = createFilter(b0, b1, 0.0, a, 0.0);

    generateSineWave(sineBuffer, length, cutoffFrequency, 1.0);

    for (int i = 0; i < length; i++) {
        processSignal(sineBuffer[i], &filter, &output);
        printf("%.16f\n", output);
        input = sineBuffer[i];
    }

    return 0;
}