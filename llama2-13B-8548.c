//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATASET_SIZE 1000
#define FEATURES 5
#define CLASS_SIZE 2

typedef struct {
    int age;
    int income;
    int education;
    int occupation;
    int marital_status;
} customer_t;

typedef struct {
    int label;
    customer_t *customer;
} example_t;

void load_dataset(example_t *dataset) {
    int i;
    for (i = 0; i < DATASET_SIZE; i++) {
        customer_t customer;
        // Generate random data for customer
        customer.age = (int)(rand() % 40) + 20;
        customer.income = (int)(rand() % 100) + 20000;
        customer.education = (int)(rand() % 4) + 1;
        customer.occupation = (int)(rand() % 4) + 1;
        customer.marital_status = (int)(rand() % 2) + 1;
        dataset[i].label = (customer.age > 30) ? 1 : 0;
        dataset[i].customer = &customer;
    }
}

void analyze_dataset(example_t *dataset) {
    int i, j;
    int feature_count = 0;
    int class_count = 0;
    int total_count = 0;

    // Calculate feature distribution
    for (i = 0; i < DATASET_SIZE; i++) {
        customer_t *customer = dataset[i].customer;
        feature_count++;
        if (customer->age > 30) {
            class_count++;
        }
        total_count++;
    }

    // Print feature distribution
    printf("Feature Distribution:\n");
    printf("Age: %d (%d%%)\n", feature_count, (int)(100 * feature_count / total_count));
    printf("Income: %d (%d%%)\n", feature_count, (int)(100 * feature_count / total_count));
    printf("Education: %d (%d%%)\n", feature_count, (int)(100 * feature_count / total_count));
    printf("Occupation: %d (%d%%)\n", feature_count, (int)(100 * feature_count / total_count));
    printf("Marital Status: %d (%d%%)\n", feature_count, (int)(100 * feature_count / total_count));

    // Print class distribution
    printf("Class Distribution:\n");
    printf("Class 0: %d (%d%%)\n", class_count, (int)(100 * class_count / total_count));
    printf("Class 1: %d (%d%%)\n", class_count, (int)(100 * class_count / total_count));
}

int main() {
    example_t dataset[DATASET_SIZE];

    load_dataset(dataset);
    analyze_dataset(dataset);

    return 0;
}