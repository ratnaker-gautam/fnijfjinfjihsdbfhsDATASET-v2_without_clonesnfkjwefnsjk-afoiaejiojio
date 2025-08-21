//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

float sine(float freq, float t) {
    return sin(2*PI*freq*t);
}

float square(float freq, float t) {
    return sin(2*PI*freq*t) > 0? 1 : -1;
}

float triangle(float freq, float t) {
    float x = sin(2*PI*freq*t);
    return (x >= 0)? x : x + 2*PI;
}

float sawtooth(float freq, float t) {
    return 2*sin(2*PI*freq*t) - 1;
}

void generate_tone(float freq, float t, float (*func)(float, float)) {
    printf("%f ", (*func)(freq, t));
}

void generate_tones(float freq1, float freq2, float t, float (*func1)(float, float), float (*func2)(float, float)) {
    generate_tone(freq1, t, func1);
    generate_tone(freq2, t, func2);
}

void generate_chord(float freq1, float freq2, float freq3, float t, float (*func1)(float, float), float (*func2)(float, float), float (*func3)(float, float)) {
    generate_tones(freq1, freq2, t, func1, func2);
    generate_tone(freq3, t, func3);
}

int main() {
    float freq1 = 440;
    float freq2 = 880;
    float freq3 = 1320;

    int duration = 5;
    float t = 0;
    while (t < duration) {
        generate_chord(freq1, freq2, freq3, t, sine, square, sawtooth);
        t += 1/44100.0;
    }

    return 0;
}