//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define MAX_ELEMENTS 1000

typedef struct {
    double value;
    double time;
} Element;

void addElement(Element *array, int *size, double value, double time) {
    if (*size >= MAX_ELEMENTS) {
        printf("Error: Maximum number of elements reached.\n");
        exit(1);
    }
    array[*size].value = value;
    array[*size].time = time;
    (*size)++;
}

void printElements(Element *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%g @ %g\n", array[i].value, array[i].time);
    }
}

int main() {
    Element elements[MAX_ELEMENTS];
    int size = 0;
    double frequency = 440.0;
    double amplitude = 1.0;
    double phase = 0.0;
    double t = 0.0;
    double dt = 1.0 / 44100.0;

    addElement(elements, &size, amplitude, t);
    while (t < 1.0) {
        t += dt;
        double value = amplitude * sin(2.0 * PI * frequency * t + phase);
        addElement(elements, &size, value, t);
    }

    printf("Sine wave with frequency %g Hz, amplitude %g, and phase %g:\n", frequency, amplitude, phase);
    printElements(elements, size);

    return 0;
}