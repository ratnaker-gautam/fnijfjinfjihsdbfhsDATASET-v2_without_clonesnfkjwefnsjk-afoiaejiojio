//Gemma-7B DATASET v1.0 Category: QR code generator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 255

void qr_code_generator(char *data)
{
    int i, j, k, l, size, data_len;
    int matrix[MAX_SIZE][MAX_SIZE];
    char code[MAX_SIZE];

    data_len = strlen(data);
    size = data_len / 8 + 1;
    for (i = 0; i < size; i++)
    {
        for (j = 0; j < size; j++)
        {
            matrix[i][j] = 0;
        }
    }

    k = 0;
    for (i = 0; i < data_len; i++)
    {
        for (j = 0; j < 8; j++)
        {
            matrix[k][j] = data[i] & (1 << j) ? 1 : 0;
        }
        k++;
    }

    l = 0;
    for (i = 0; i < size; i++)
    {
        for (j = 0; j < size; j++)
        {
            code[l++] = matrix[i][j] ? '#' : ' ';
        }
    }

    code[l] = '\0';
    printf("%s", code);
}

int main()
{
    char data[] = "Hello, world!";
    qr_code_generator(data);

    return 0;
}