//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <limits.h>

int main() {

    // Initialize variables
    char genome[1000000];
    int length = 0;
    int num_a = 0;
    int num_c = 0;
    int num_g = 0;
    int num_t = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Generate the genome
    for (int i = 0; i < 1000000; i++) {
        char base = rand() % 4;
        switch (base) {
            case 0:
                genome[i] = 'A';
                num_a++;
                break;
            case 1:
                genome[i] = 'C';
                num_c++;
                break;
            case 2:
                genome[i] = 'G';
                num_g++;
                break;
            case 3:
                genome[i] = 'T';
                num_t++;
                break;
            default:
                break;
        }
        length++;
    }

    // Print the genome
    printf("Genome length: %d\n", length);
    printf("Genome: %s\n", genome);

    // Print the base frequencies
    printf("A: %.2f%%\n", (float)num_a / length * 100);
    printf("C: %.2f%%\n", (float)num_c / length * 100);
    printf("G: %.2f%%\n", (float)num_g / length * 100);
    printf("T: %.2f%%\n", (float)num_t / length * 100);

    return 0;
}