//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define DATASET_SIZE 1000
#define FEATURES 5
#define CLASS_SIZE 2

typedef struct {
    int age;
    int income;
    char gender[5];
    int education;
    int occupation;
} customer_t;

customer_t customers[DATASET_SIZE];

void load_data() {
    int i, j;
    for (i = 0; i < DATASET_SIZE; i++) {
        for (j = 0; j < FEATURES; j++) {
            customers[i].age = (i % 2 == 0) ? 25 + (j * 5) : 35 + (j * 5);
            customers[i].income = (i % 2 == 0) ? 50000 + (j * 1000) : 75000 + (j * 1000);
            customers[i].gender[j] = (i % 2 == 0) ? 'M' : 'F';
            customers[i].education = (i % 2 == 0) ? 1 + (j * 2) : 2 + (j * 2);
            customers[i].occupation = (i % 2 == 0) ? "Student" : "Working";
        }
    }
}

void find_cluster(customer_t *customers, int size, int k) {
    int i, j, cluster = 0;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            if (i == j) continue;
            if (distance(customers[i], customers[j]) < 3) {
                cluster++;
                if (cluster > k) break;
            }
        }
    }
    printf("Cluster: %d\n", cluster);
}

int distance(customer_t a, customer_t b) {
    int distance = 0;
    distance += abs(a.age - b.age);
    distance += abs(a.income - b.income);
    distance += strcmp(a.gender, b.gender);
    distance += abs(a.education - b.education);
    distance += strcmp(a.occupation, b.occupation);
    return distance;
}

int main() {
    load_data();
    find_cluster(customers, DATASET_SIZE, 3);
    return 0;
}