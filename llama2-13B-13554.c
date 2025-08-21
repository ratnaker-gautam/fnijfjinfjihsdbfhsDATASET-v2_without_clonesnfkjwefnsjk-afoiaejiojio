//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_DIGITS 10
#define MAX_RECORDS 1000

// Structure to hold a single record
typedef struct {
    int age;
    char gender[5];
    int income;
    int education;
} record_t;

// Function to generate random data
void generate_data(record_t *records, int num_records) {
    srand(time(NULL));
    for (int i = 0; i < num_records; i++) {
        records[i].age = rand() % 100 + 1;
        records[i].gender[0] = 'M' + (rand() % 2);
        records[i].income = rand() % 10000 + 1;
        records[i].education = rand() % 10 + 1;
    }
}

// Function to calculate the similarity between two records
int calculate_similarity(record_t *record1, record_t *record2) {
    int similarity = 0;
    similarity += abs(record1->age - record2->age);
    similarity += strcmp(record1->gender, record2->gender);
    similarity += abs(record1->income - record2->income);
    similarity += abs(record1->education - record2->education);
    return similarity;
}

// Function to find the k-closest records to a given record
void find_k_closest(record_t *records, int num_records, int k) {
    int i, j, min_similarity = 1000;
    record_t *closest_records = NULL;
    for (i = 0; i < num_records; i++) {
        for (j = i + 1; j < num_records; j++) {
            int similarity = calculate_similarity(records + i, records + j);
            if (similarity < min_similarity) {
                min_similarity = similarity;
                closest_records = records + j;
            }
        }
    }
    // Print the k closest records
    for (int k = 0; k < k; k++) {
        printf("%d. %d %c %d %d\n", k + 1, closest_records->age, closest_records->gender, closest_records->income, closest_records->education);
    }
}

int main() {
    // Generate 1000 random records
    record_t records[MAX_RECORDS];
    generate_data(records, MAX_RECORDS);

    // Find the 5 closest records to the record with age 25, gender "M", income 5000, education 5
    int k = 5;
    find_k_closest(records, MAX_RECORDS, k);

    return 0;
}