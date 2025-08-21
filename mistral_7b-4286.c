//MISTRAL-7B DATASET v1.0 Category: Data structures visualization ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BINS 10

typedef struct HistogramNode {
    int frequency;
    char bin_label[2];
} HistogramNode;

void print_histogram(HistogramNode histogram[]) {
    int max_frequency = 0;
    int i;

    for (i = 0; i < MAX_BINS; i++) {
        if (histogram[i].frequency > max_frequency) {
            max_frequency = histogram[i].frequency;
        }
    }

    for (i = 0; i < MAX_BINS; i++) {
        int bar_length = (histogram[i].frequency * 40) / max_frequency;
        printf("\033[1;31m%c|", 174); // top-left corner
        printf("%s%s", histogram[i].bin_label, "");
        int j;
        for (j = 0; j < bar_length; j++) {
            printf("\033[1;32m%c", 174); // right side of the bar
        }
        printf("\033[0m"); // reset color
        printf("%d\n", histogram[i].frequency);
    }
}

int main() {
    int data[] = {1, 2, 3, 4, 5, 5, 5, 5, 5, 6, 6, 6, 7, 7, 7, 8, 8, 9};
    int data_size = sizeof(data) / sizeof(data[0]);
    HistogramNode histogram[MAX_BINS];

    int i;
    for (i = 0; i < MAX_BINS; i++) {
        histogram[i].frequency = 0;
        if (i < 10) {
            sprintf(histogram[i].bin_label, "%d-", i + 1);
        } else {
            strcpy(histogram[i].bin_label, "10+");
        }
    }

    for (i = 0; i < data_size; i++) {
        int bin = data[i] / 10;
        histogram[bin].frequency++;
    }

    print_histogram(histogram);

    return 0;
}