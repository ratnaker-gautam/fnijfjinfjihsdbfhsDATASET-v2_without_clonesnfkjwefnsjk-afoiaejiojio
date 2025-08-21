//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DATA_SIZE 10000

typedef struct {
    int id;
    char name[80];
    int score;
} Data;

void generate_random_data(Data* data, int size) {
    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        data[i].id = rand() % 10000;
        sprintf(data[i].name, "Name_%d", data[i].id);
        data[i].score = rand() % 100;
    }
}

void quick_sort(Data* data, int left, int right) {
    int i = left, j = right;
    Data pivot = data[(left + right) / 2];

    while (i <= j) {
        while (data[i].score > pivot.score)
            i++;
        while (data[j].score < pivot.score)
            j--;
        if (i <= j) {
            Data temp = data[i];
            data[i] = data[j];
            data[j] = temp;
            i++;
            j--;
        }
    }

    if (left < j)
        quick_sort(data, left, j);
    if (i < right)
        quick_sort(data, i, right);
}

void print_data(Data* data, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d - %s - %d\n", data[i].id, data[i].name, data[i].score);
    }
}

int main() {
    Data data[MAX_DATA_SIZE];
    int size = rand() % MAX_DATA_SIZE + 1;

    generate_random_data(data, size);
    quick_sort(data, 0, size - 1);
    print_data(data, size);

    return 0;
}