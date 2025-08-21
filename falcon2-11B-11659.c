//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

int main(int argc, char **argv) {
    char *str = "";
    double result = 0.0;

    if (argc > 1) {
        str = argv[1];
    }

    switch (tolower(str[0])) {
        case 'a':
            result = atan(str[1] - '0') * (str[2] - '0') / (str[3] - '0');
            break;

        case 'c':
            result = pow(str[1] - '0', str[2] - '0') / pow(str[3] - '0', str[4] - '0');
            break;

        case 'd':
            result = sqrt(str[1] - '0') - str[2] - '0';
            break;

        case'm':
            result = log10(str[1] - '0') - str[2] - '0';
            break;

        case 'r':
            result = strtod(str, NULL) / strtod(argv[2], NULL);
            break;

        case's':
            result = strtod(str, NULL) * strtod(argv[2], NULL);
            break;

        case 't':
            result = strtod(str, NULL) - strtod(argv[2], NULL);
            break;

        case 'v':
            result = strtod(str, NULL) / strtod(argv[2], NULL);
            break;

        default:
            printf("Invalid operation\n");
            break;
    }

    printf("%f\n", result);
    return 0;
}