//Gemma-7B DATASET v1.0 Category: Binary Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char input_buffer[MAX_BUFFER_SIZE];
    char output_buffer[MAX_BUFFER_SIZE];

    int input_length = 0;
    int output_length = 0;

    int i = 0;

    // Asynchronous conversion loop
    while (1)
    {
        // Read input from the user
        int read_bytes = read(0, input_buffer, MAX_BUFFER_SIZE);

        // Check if the user has entered an end-of-line character
        if (read_bytes > 0 && input_buffer[0] == '\n')
        {
            break;
        }

        // Convert the input to uppercase
        for (i = 0; i < read_bytes; i++)
        {
            input_buffer[i] = toupper(input_buffer[i]);
        }

        // Calculate the number of digits in the input
        int num_digits = 0;
        for (i = 0; input_buffer[i] != '\0'; i++)
        {
            if (input_buffer[i] >= '0' && input_buffer[i] <= '9')
            {
                num_digits++;
            }
        }

        // Convert the input to binary
        int binary = 0;
        for (i = 0; i < num_digits; i++)
        {
            binary += (input_buffer[i] - '0') * pow(2, num_digits - i - 1);
        }

        // Write the output to the user
        output_length = snprintf(output_buffer, MAX_BUFFER_SIZE, "The binary value of %s is: %d", input_buffer, binary);
        write(1, output_buffer, output_length);

        // Clear the input buffer
        memset(input_buffer, 0, MAX_BUFFER_SIZE);
        input_length = 0;
    }

    return 0;
}