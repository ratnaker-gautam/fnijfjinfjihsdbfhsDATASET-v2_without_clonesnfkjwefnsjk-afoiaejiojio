//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATASET_SIZE 10000
#define FEATURES 5

struct data_point {
    int age;
    int income;
    int education;
    int occupation;
    int happiness;
};

void generate_dataset(struct data_point *data, int num_data) {
    int i, j;
    for (i = 0; i < num_data; i++) {
        data[i].age = rand() % 50 + 20;
        data[i].income = rand() % 100000 + 20000;
        data[i].education = rand() % 4 + 1;
        data[i].occupation = rand() % 5 + 1;
        data[i].happiness = rand() % 10 + 5;
    }
}

void build_model(struct data_point *data, int num_data) {
    int i, j;
    for (i = 0; i < num_data; i++) {
        for (j = i + 1; j < num_data; j++) {
            if (data[i].income > data[j].income) {
                struct data_point temp = data[i];
                data[i] = data[j];
                data[j] = temp;
            }
        }
    }
}

void predict_happiness(struct data_point *data, int num_data) {
    int i;
    for (i = 0; i < num_data; i++) {
        data[i].happiness = data[i].income / 10000 + data[i].education / 4;
    }
}

int main() {
    struct data_point data[DATASET_SIZE];
    generate_dataset(data, DATASET_SIZE);
    build_model(data, DATASET_SIZE);
    predict_happiness(data, DATASET_SIZE);
    return 0;
}