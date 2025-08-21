//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024
#define WINDOW_SIZE 512

int main() {
    FILE *input_file, *output_file;
    short int input_buffer[BUFFER_SIZE];
    short int output_buffer[BUFFER_SIZE];
    int i, j, k, n, m;
    float window[WINDOW_SIZE];
    float sum = 0.0;

    //Generate Hanning window
    for(i=0; i<WINDOW_SIZE; i++) {
        window[i] = 0.5*(1.0 - cos(2*M_PI*i/(WINDOW_SIZE-1)));
    }

    //Open input and output files
    input_file = fopen("input.wav", "rb");
    output_file = fopen("output.wav", "wb");

    //Check if files are opened successfully
    if(input_file == NULL || output_file == NULL) {
        printf("Error opening files\n");
        exit(1);
    }

    //Read input file header
    fseek(input_file, 0, SEEK_SET);
    fread(&n, sizeof(int), 1, input_file);
    fread(&m, sizeof(int), 1, input_file);

    //Initialize output file header
    fwrite(&n, sizeof(int), 1, output_file);
    fwrite(&m, sizeof(int), 1, output_file);

    //Loop through input file
    while(!feof(input_file)) {
        //Read buffer from input file
        fread(input_buffer, sizeof(short int), BUFFER_SIZE, input_file);

        //Apply Hanning window
        for(i=0; i<BUFFER_SIZE; i++) {
            for(j=0; j<WINDOW_SIZE; j++) {
                if(i>=j && i<(j+WINDOW_SIZE)) {
                    sum += input_buffer[i]*window[j];
                }
            }
        }

        //Normalize sum
        sum /= WINDOW_SIZE;

        //Write buffer to output file
        for(i=0; i<BUFFER_SIZE; i++) {
            output_buffer[i] = (short int)round(sum*32767.0);
        }

        //Write buffer to output file
        fwrite(output_buffer, sizeof(short int), BUFFER_SIZE, output_file);
    }

    //Close input and output files
    fclose(input_file);
    fclose(output_file);

    return 0;
}