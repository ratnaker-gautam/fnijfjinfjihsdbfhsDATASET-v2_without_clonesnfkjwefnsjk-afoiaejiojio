//Falcon2-11B DATASET v1.0 Category: Color Code Converter ; Style: light-weight
#include<stdio.h>
#include<stdlib.h>

int main()
{
    // Define the RGB colors
    char red[] = {0xFF, 0x00, 0x00};
    char green[] = {0x00, 0xFF, 0x00};
    char blue[] = {0x00, 0x00, 0xFF};

    // Convert the RGB color to HEX
    printf("RGB Color: ");
    for(int i = 0; i < 3; i++)
    {
        printf("%X ", red[i]);
    }
    printf("\n");

    printf("HEX Color: ");
    for(int i = 0; i < 3; i++)
    {
        printf("%X ", red[i]);
    }
    printf("\n");

    // Convert the HEX color to RGB
    printf("RGB Color: ");
    for(int i = 0; i < 3; i++)
    {
        printf("%X ", (int) (red[i] / 16) + 1);
    }
    printf("\n");

    printf("HEX Color: ");
    for(int i = 0; i < 3; i++)
    {
        printf("%X ", (int) (red[i] / 16) + 1);
    }
    printf("\n");

    // Convert the RGB color to HEX
    printf("RGB Color: ");
    for(int i = 0; i < 3; i++)
    {
        printf("%X ", (int) (red[i] / 16) + 1);
    }
    printf("\n");

    printf("HEX Color: ");
    for(int i = 0; i < 3; i++)
    {
        printf("%X ", (int) (red[i] / 16) + 1);
    }
    printf("\n");

    return 0;
}