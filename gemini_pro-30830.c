//GEMINI-pro DATASET v1.0 Category: Temperature Converter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

enum { CELSIUS, FAHRENHEIT };

static double convert(double temp, int from, int to) {
    switch (from) {
        case CELSIUS:
            switch (to) {
                case CELSIUS: return temp;
                case FAHRENHEIT: return temp * 9 / 5 + 32;
                default: return temp;
            }
        case FAHRENHEIT:
            switch (to) {
                case CELSIUS: return (temp - 32) * 5 / 9;
                case FAHRENHEIT: return temp;
                default: return temp;
            }
        default: return temp;
    }
}

int main(int argc, char **argv) {
    double temp;
    int from, to;
    if (argc < 2) {
        fprintf(stderr, "Usage: %s [--help] temperature\n", argv[0]);
        return 1;
    }
    if (!strcmp(argv[1], "--help")) {
        printf("Usage: %s [--help] temperature\n", argv[0]);
        printf("Convert temperature between Celsius and Fahrenheit.\n");
        printf("Temperature can be specified in the following formats:\n");
        printf("  <degrees>\n");
        printf("  <degrees>C\n");
        printf("  <degrees>F\n");
        printf("Use «--help» to display this message.\n");
        return 0;
    }
    if (sscanf(argv[1], "%lf%*[Cc]", &temp) == 1) from = CELSIUS;
    else if (sscanf(argv[1], "%lf%*[Ff]", &temp) == 1) from = FAHRENHEIT;
    else if (sscanf(argv[1], "%lf", &temp) == 1) from = CELSIUS;
    else {
        fprintf(stderr, "Invalid temperature format: %s\n", argv[1]);
        return 1;
    }
    if (argc < 3) to = from == CELSIUS ? FAHRENHEIT : CELSIUS;
    else if (!strcmp(argv[2], "C") || !strcmp(argv[2], "c")) to = CELSIUS;
    else if (!strcmp(argv[2], "F") || !strcmp(argv[2], "f")) to = FAHRENHEIT;
    else {
        fprintf(stderr, "Invalid conversion type: %s\n", argv[2]);
        return 1;
    }
    printf("%g %s => %g %s\n", temp, from == CELSIUS ? "C" : "F", convert(temp, from, to), to == CELSIUS ? "C" : "F");
    return 0;
}