//Gemma-7B DATASET v1.0 Category: QR code generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 25
#define HEIGHT 25

#define BLACK 0
#define WHITE 1

int main()
{
    // Define the QR code data
    char data[] = "HELLO WORLD!";

    // Allocate memory for the QR code matrix
    int **matrix = (int**)malloc(WIDTH * sizeof(int*) + HEIGHT * sizeof(int));
    for (int i = 0; i < WIDTH; i++)
    {
        matrix[i] = (int*)malloc(HEIGHT * sizeof(int));
    }

    // Generate the QR code
    qr_encode(data, matrix);

    // Print the QR code
    for (int i = 0; i < WIDTH; i++)
    {
        for (int j = 0; j < HEIGHT; j++)
        {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    // Free the memory
    for (int i = 0; i < WIDTH; i++)
    {
        free(matrix[i]);
    }
    free(matrix);

    return 0;
}

void qr_encode(char *data, int **matrix)
{
    // Convert the data into a binary string
    int data_len = strlen(data);
    char bin_data[data_len * 8];
    int i = 0;
    for (char *p = data; *p != '\0'; p++)
    {
        sprintf(bin_data + i, "%08b", *p);
        i += 8;
    }

    // Calculate the number of modules
    int num_modules = (data_len + 7) / 8;

    // Create the QR code matrix
    matrix[0][0] = num_modules + 1;
    matrix[0][1] = (num_modules + 1) / 2;

    // Encode the data into the QR code matrix
    for (int r = 0; r < num_modules; r++)
    {
        for (int c = 0; c < num_modules; c++)
        {
            int module_num = bin_data[r * num_modules + c] & 0x1;
            matrix[r + 1][c + 1] = module_num;
        }
    }
}