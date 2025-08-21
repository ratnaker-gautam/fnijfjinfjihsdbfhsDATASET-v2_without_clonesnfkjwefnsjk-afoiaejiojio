//Code Llama-13B DATASET v1.0 Category: Temperature monitor ; Style: secure
/*
 * Temperature monitor program in a secure style
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to read temperature
float read_temperature(void) {
    float temp = 0.0f;

    // Read temperature from sensor
    temp = (float)rand() / RAND_MAX * 100;

    // Check if temperature is within safe range
    if (temp < 0 || temp > 50) {
        printf("Error: Temperature out of range\n");
        exit(1);
    }

    return temp;
}

// Function to log temperature
void log_temperature(float temp) {
    // Log temperature to file
    FILE *fp = fopen("temperature.log", "a");
    fprintf(fp, "%f\n", temp);
    fclose(fp);
}

// Function to check temperature threshold
void check_temperature(float temp) {
    if (temp > 40) {
        printf("Temperature above threshold\n");
        exit(1);
    }
}

// Main program
int main(void) {
    float temp = 0.0f;

    // Read temperature from sensor
    temp = read_temperature();

    // Log temperature to file
    log_temperature(temp);

    // Check temperature threshold
    check_temperature(temp);

    return 0;
}