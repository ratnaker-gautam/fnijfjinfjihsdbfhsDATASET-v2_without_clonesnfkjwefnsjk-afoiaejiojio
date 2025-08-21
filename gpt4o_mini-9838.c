//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SAMPLES 1000
#define NUM_CLASSES 5

typedef struct {
    float height;
    float weight;
    int class; // Class can be 0, 1, 2, 3, or 4
} DataSample;

void generateData(DataSample samples[]) {
    srand(time(0));
    for (int i = 0; i < NUM_SAMPLES; i++) {
        samples[i].height = ((float)(rand() % 100) + 150); // Height will be between 150 - 250 cm
        samples[i].weight = ((float)(rand() % 100) + 50);  // Weight will be between 50 - 150 kg
        samples[i].class = rand() % NUM_CLASSES;            // Random class from 0 to 4
    }
}

void printData(DataSample samples[]) {
    printf("Sample Data:\n");
    printf("Height | Weight | Class\n");
    for (int i = 0; i < NUM_SAMPLES; i++) {
        printf("%.2f   | %.2f   | %d\n", samples[i].height, samples[i].weight, samples[i].class);
    }
}

void calculateStatistics(DataSample samples[]) {
    float heightSum[NUM_CLASSES] = {0};
    float weightSum[NUM_CLASSES] = {0};
    int count[NUM_CLASSES] = {0};

    for (int i = 0; i < NUM_SAMPLES; i++) {
        heightSum[samples[i].class] += samples[i].height;
        weightSum[samples[i].class] += samples[i].weight;
        count[samples[i].class]++;
    }

    printf("\nStatistics by Class:\n");
    printf("Class | Avg Height | Avg Weight\n");
    for (int i = 0; i < NUM_CLASSES; i++) {
        if (count[i] > 0) {
            printf("%d     | %.2f      | %.2f\n", i, heightSum[i]/count[i], weightSum[i]/count[i]);
        } else {
            printf("%d     | N/A       | N/A\n", i);
        }
    }
}

void visualizeData(DataSample samples[]) {
    printf("\nData Visualization:\n");
    printf("Class Distribution:\n");
    int classCount[NUM_CLASSES] = {0};

    for (int i = 0; i < NUM_SAMPLES; i++) {
        classCount[samples[i].class]++;
    }

    for (int i = 0; i < NUM_CLASSES; i++) {
        printf("Class %d: ", i);
        for (int j = 0; j < classCount[i]; j += (classCount[i] / 10 ? (classCount[i] / 10) : 1)) {
            printf("*");
        }
        printf(" (%d samples)\n", classCount[i]);
    }
}

int main() {
    DataSample samples[NUM_SAMPLES];
    
    generateData(samples);
    printData(samples);
    calculateStatistics(samples);
    visualizeData(samples);

    return 0;
}