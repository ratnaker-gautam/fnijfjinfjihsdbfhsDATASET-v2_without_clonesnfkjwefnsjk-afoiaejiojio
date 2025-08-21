//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the sample rate and the number of samples
#define SAMPLE_RATE 44100
#define NUM_SAMPLES 1024

// Define the input signal
double input_signal[NUM_SAMPLES];

// Define the output signal
double output_signal[NUM_SAMPLES];

// Define the filter coefficients
double filter_coefficients[5] = {0.2, 0.4, 0.6, 0.8, 1.0};

// Define the filter order
#define FILTER_ORDER 4

// Function to generate the input signal
void generate_input_signal()
{
    for (int i = 0; i < NUM_SAMPLES; i++)
    {
        input_signal[i] = sin(2 * M_PI * 1000 * i / SAMPLE_RATE);
    }
}

// Function to apply the filter to the input signal
void apply_filter()
{
    for (int i = 0; i < NUM_SAMPLES; i++)
    {
        // Calculate the output sample
        output_signal[i] = 0;
        for (int j = 0; j <= FILTER_ORDER; j++)
        {
            if (i - j >= 0)
            {
                output_signal[i] += filter_coefficients[j] * input_signal[i - j];
            }
        }
    }
}

// Function to write the output signal to a file
void write_output_signal()
{
    FILE *fp = fopen("output.txt", "w");
    for (int i = 0; i < NUM_SAMPLES; i++)
    {
        fprintf(fp, "%f\n", output_signal[i]);
    }
    fclose(fp);
}

int main()
{
    // Generate the input signal
    generate_input_signal();

    // Apply the filter to the input signal
    apply_filter();

    // Write the output signal to a file
    write_output_signal();

    return 0;
}