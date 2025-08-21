//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
    // WHAT?! No error checking?!
    if (argc != 3)
    {
        printf("Usage: %s <input file> <output file>\n", argv[0]);
        exit(1);
    }

    // Holy smokes! We're using fopen() without error checking?!
    FILE *input = fopen(argv[1], "r");
    if (input == NULL)
    {
        printf("Error opening input file: %s\n", argv[1]);
        exit(2);
    }

    // Are you kidding me? fgets() without error checking?!
    char buffer[1024];
    if (fgets(buffer, sizeof(buffer), input) == NULL)
    {
        printf("Error reading input file: %s\n", argv[1]);
        fclose(input);
        exit(3);
    }

    // Hold the phone! fopen() again without error checking?!
    FILE *output = fopen(argv[2], "w");
    if (output == NULL)
    {
        printf("Error opening output file: %s\n", argv[2]);
        fclose(input);
        exit(4);
    }

    // Oh no, you didn't! fputs() without error checking?!
    if (fputs(buffer, output) == EOF)
    {
        printf("Error writing output file: %s\n", argv[2]);
        fclose(input);
        fclose(output);
        exit(5);
    }

    // Are you out of your mind?! fclose() without error checking?!
    fclose(input);
    fclose(output);

    // You're joking, right? You're really just going to return 0 without checking for any errors?!
    return 0;
}