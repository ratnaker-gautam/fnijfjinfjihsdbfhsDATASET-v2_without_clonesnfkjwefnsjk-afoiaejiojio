//Gemma-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create a simulated C genome sequence
    char genome[10000];
    for (int i = 0; i < 10000; i++)
    {
        genome[i] = 'A' + rand() % 4;
    }

    // Print the genome sequence
    for (int i = 0; i < 10000; i++)
    {
        printf("%c", genome[i]);
    }

    printf("\n");

    // Count the number of occurrences of each nucleotide
    int counts[4] = {0};
    for (int i = 0; i < 10000; i++)
    {
        switch (genome[i])
        {
            case 'A':
                counts[0]++;
                break;
            case 'C':
                counts[1]++;
                break;
            case 'G':
                counts[2]++;
                break;
            case 'T':
                counts[3]++;
                break;
        }
    }

    // Print the nucleotide counts
    for (int i = 0; i < 4; i++)
    {
        printf("Nucleotide %c occurs %d times.\n", 'A' + i, counts[i]);
    }

    return 0;
}