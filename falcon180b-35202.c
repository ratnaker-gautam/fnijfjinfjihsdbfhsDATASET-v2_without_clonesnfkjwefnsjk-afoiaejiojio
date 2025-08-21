//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_DATA 1000000
#define MAX_BINS 1000

double data[MAX_DATA];
int num_data;
int max_bin_count;
int bin_size;
int bin_counts[MAX_BINS];

void generate_data(int num_data, double min, double max) {
    srand(time(NULL));
    for (int i = 0; i < num_data; i++) {
        data[i] = min + (max - min) * rand() / RAND_MAX;
    }
}

void count_bins(double min, double max, int num_bins) {
    for (int i = 0; i < num_bins; i++) {
        bin_counts[i] = 0;
    }
    for (int i = 0; i < num_data; i++) {
        int bin_index = (int) ((data[i] - min) / (max - min) * num_bins);
        if (bin_index >= 0 && bin_index < num_bins) {
            bin_counts[bin_index]++;
        }
    }
}

void print_histogram(int num_bins) {
    printf("Bin\tCount\n");
    for (int i = 0; i < num_bins; i++) {
        printf("%d\t%d\n", i, bin_counts[i]);
    }
}

int main() {
    int num_data;
    printf("Enter the number of data points: ");
    scanf("%d", &num_data);

    double min, max;
    printf("Enter the minimum and maximum values: ");
    scanf("%lf%lf", &min, &max);

    generate_data(num_data, min, max);

    int num_bins;
    printf("Enter the number of bins: ");
    scanf("%d", &num_bins);

    count_bins(min, max, num_bins);

    print_histogram(num_bins);

    return 0;
}