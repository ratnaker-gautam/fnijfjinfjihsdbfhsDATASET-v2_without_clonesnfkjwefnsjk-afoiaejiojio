//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUM_FACTORS 100

typedef struct {
    int num_factors;
    int factors[MAX_NUM_FACTORS];
} FactorTable;

void init_factors(FactorTable *table) {
    table->num_factors = 0;
}

void add_factor(FactorTable *table, int num) {
    if (table->num_factors >= MAX_NUM_FACTORS) {
        printf("Error: Too many factors.\n");
        exit(1);
    }
    table->factors[table->num_factors++] = num;
}

int main() {
    srand(time(NULL));

    FactorTable factors;
    init_factors(&factors);

    int num_factors = 0;
    int num_tries = 0;
    int total_num_factors = 0;

    while (num_factors < 5 && num_tries < 1000) {
        int num = rand() % 100;
        if (num == 0 || num == 1) {
            continue;
        }
        num_tries++;
        int is_prime = 1;
        for (int i = 2; i <= sqrt(num); i++) {
            if (num % i == 0) {
                is_prime = 0;
                break;
            }
        }
        if (is_prime) {
            add_factor(&factors, num);
            num_factors++;
        }
        total_num_factors++;
    }

    if (num_factors < 5) {
        printf("No invasion possible with the given factors.\n");
        return 1;
    }

    double invasion_probability = (double)num_factors / total_num_factors;
    printf("Invasion probability: %.2f%%\n", invasion_probability * 100);

    return 0;
}