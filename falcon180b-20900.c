//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_CHAR 256
#define MAX_ENTROPY 8.0

void initialize_entropy(double entropy[MAX_CHAR])
{
    int i;
    for(i = 0; i < MAX_CHAR; i++)
    {
        entropy[i] = 0.0;
    }
}

void update_entropy(double entropy[MAX_CHAR], char c)
{
    entropy[c]++;
}

double calculate_entropy(double entropy[MAX_CHAR])
{
    int i;
    double sum = 0.0;
    for(i = 0; i < MAX_CHAR; i++)
    {
        sum += entropy[i] * log2(entropy[i]);
    }
    return sum;
}

int main()
{
    FILE *fp;
    char ch;
    double entropy[MAX_CHAR];
    initialize_entropy(entropy);

    // Open input file
    fp = fopen("input.txt", "r");
    if(fp == NULL)
    {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read input file and update entropy
    while((ch = fgetc(fp))!= EOF)
    {
        update_entropy(entropy, tolower(ch));
    }

    // Calculate and print entropy
    double entropy_value = calculate_entropy(entropy);
    if(entropy_value > MAX_ENTROPY)
    {
        printf("Entropy value exceeds maximum limit.\n");
    }
    else
    {
        printf("Entropy value: %.2f\n", entropy_value);
    }

    // Close input file
    fclose(fp);

    return 0;
}