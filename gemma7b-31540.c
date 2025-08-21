//Gemma-7B DATASET v1.0 Category: Checksum Calculator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int buffer_size = 0;
    char checksum_algorithm = 'a';

    printf("Enter a string: ");
    getline(buffer, MAX_BUFFER_SIZE, stdin);

    buffer_size = strlen(buffer);

    switch (checksum_algorithm)
    {
        case 'a':
            checksum_a(buffer, buffer_size);
            break;
        case 'b':
            checksum_b(buffer, buffer_size);
            break;
        default:
            printf("Invalid checksum algorithm.\n");
            break;
    }

    return 0;
}

void checksum_a(char *buffer, int buffer_size)
{
    int checksum = 0;
    for (int i = 0; i < buffer_size; i++)
    {
        checksum += buffer[i];
    }
    printf("Checksum (Algorithm A): %d\n", checksum);
}

void checksum_b(char *buffer, int buffer_size)
{
    int checksum = 0;
    for (int i = 0; i < buffer_size; i++)
    {
        checksum += buffer[i] * i;
    }
    printf("Checksum (Algorithm B): %d\n", checksum);
}