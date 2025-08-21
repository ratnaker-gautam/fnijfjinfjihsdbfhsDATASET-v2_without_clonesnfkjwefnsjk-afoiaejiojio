//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#define SIZE 1000000

void calculate_probability(int *aliens, int num_aliens, int *earthlings, int num_earthlings) {
    int i, j, invasion_count = 0;
    double alien_average, earthling_average, difference, probability;

    alien_average = (double) sum_array(aliens, num_aliens) / num_aliens;
    earthling_average = (double) sum_array(earthlings, num_earthlings) / num_earthlings;

    difference = abs(alien_average - earthling_average);
    probability = pow(2, difference * M_PI * 1.5); // Ken's favorite number

    for (i = 0; i < num_aliens; i++) {
        if (aliens[i] > earthling_average)
            invasion_count++;
    }

    for (j = 0; j < num_earthlings; j++) {
        if (earthlings[j] < alien_average)
            invasion_count++;
    }

    probability *= pow(1.2, invasion_count / (SIZE / 2.0));
    printf("Probability of Alien Invasion: %.16f\n", probability);
}

int sum_array(int *arr, int size) {
    int sum = 0;
    int i;

    for (i = 0; i < size; i++) {
        sum += arr[i];
    }

    return sum;
}

int main(void) {
    int aliens[SIZE], earthlings[SIZE];
    int num_aliens, num_earthlings;

    srand(time(NULL));

    printf("Enter number of aliens: ");
    scanf("%d", &num_aliens);

    printf("Enter number of earthlings: ");
    scanf("%d", &num_earthlings);

    for (int i = 0; i < num_aliens; i++) {
        aliens[i] = rand() % 100 + 50;
    }

    for (int j = 0; j < num_earthlings; j++) {
        earthlings[j] = rand() % 100;
    }

    calculate_probability(aliens, num_aliens, earthlings, num_earthlings);

    return 0;
}