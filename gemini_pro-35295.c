//GEMINI-pro DATASET v1.0 Category: Unit converter ; Style: shape shifting
#include <stdio.h>

typedef enum { FEET, INCHES, CENTIMETERS, METERS } Unit;

typedef struct {
    double value;
    Unit unit;
} Measurement;

void print_measurement(Measurement m) {
    switch (m.unit) {
    case FEET:
        printf("%.2fft", m.value);
        break;
    case INCHES:
        printf("%.2fin", m.value);
        break;
    case CENTIMETERS:
        printf("%.2fcm", m.value);
        break;
    case METERS:
        printf("%.2fm", m.value);
        break;
    }
}

Measurement convert_measurement(Measurement m, Unit to) {
    switch (m.unit) {
    case FEET:
        switch (to) {
        case FEET:
            return m;
        case INCHES:
            return (Measurement) { .value = m.value * 12, .unit = INCHES };
        case CENTIMETERS:
            return (Measurement) { .value = m.value * 30.48, .unit = CENTIMETERS };
        case METERS:
            return (Measurement) { .value = m.value * 0.3048, .unit = METERS };
        }
    case INCHES:
        switch (to) {
        case FEET:
            return (Measurement) { .value = m.value / 12, .unit = FEET };
        case INCHES:
            return m;
        case CENTIMETERS:
            return (Measurement) { .value = m.value * 2.54, .unit = CENTIMETERS };
        case METERS:
            return (Measurement) { .value = m.value * 0.0254, .unit = METERS };
        }
    case CENTIMETERS:
        switch (to) {
        case FEET:
            return (Measurement) { .value = m.value / 30.48, .unit = FEET };
        case INCHES:
            return (Measurement) { .value = m.value / 2.54, .unit = INCHES };
        case CENTIMETERS:
            return m;
        case METERS:
            return (Measurement) { .value = m.value / 100, .unit = METERS };
        }
    case METERS:
        switch (to) {
        case FEET:
            return (Measurement) { .value = m.value * 3.281, .unit = FEET };
        case INCHES:
            return (Measurement) { .value = m.value * 39.37, .unit = INCHES };
        case CENTIMETERS:
            return (Measurement) { .value = m.value * 100, .unit = CENTIMETERS };
        case METERS:
            return m;
        }
    }
}

int main() {
    Measurement m = (Measurement) { .value = 1.5, .unit = METERS };
    printf("Original measurement: ");
    print_measurement(m);
    printf("\n");

    Measurement converted = convert_measurement(m, INCHES);
    printf("Converted measurement: ");
    print_measurement(converted);
    printf("\n");

    return 0;
}