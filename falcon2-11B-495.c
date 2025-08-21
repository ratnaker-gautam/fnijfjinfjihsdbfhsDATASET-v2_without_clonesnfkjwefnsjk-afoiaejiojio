//Falcon2-11B DATASET v1.0 Category: Temperature Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 10

typedef struct {
    char in_temp[MAX_LEN];
    char out_temp[MAX_LEN];
    char err_msg[MAX_LEN];
} temperature_t;

temperature_t convert_temp(double in_temp) {
    temperature_t result;
    char *units[3] = {"C", "F", "K"};

    result.in_temp[0] = '\0';
    sprintf(result.in_temp, "%1.1f", in_temp);
    int index = 0;

    while (result.in_temp[index]!= '\0') {
        if (result.in_temp[index] == '.') {
            index++;
        }
        index++;
    }

    result.out_temp[0] = '\0';
    sprintf(result.out_temp, "%1.1f", (in_temp - 32) * 5 / 9);
    index = 0;

    while (result.out_temp[index]!= '\0') {
        if (result.out_temp[index] == '.') {
            index++;
        }
        index++;
    }

    result.err_msg[0] = '\0';
    sprintf(result.err_msg, "%s -> %s", result.in_temp, result.out_temp);

    return result;
}

int main() {
    temperature_t result;
    result = convert_temp(0.0);
    printf("%s\n", result.err_msg);

    result = convert_temp(32.0);
    printf("%s\n", result.err_msg);

    result = convert_temp(100.0);
    printf("%s\n", result.err_msg);

    result = convert_temp(212.0);
    printf("%s\n", result.err_msg);

    result = convert_temp(1000.0);
    printf("%s\n", result.err_msg);

    return 0;
}