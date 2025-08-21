//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    char name[20];
} Person;

void bucketSort(Person arr[], int n) {
    int i, j, bucket, index;
    Person *temp;
    int *indices;
    int bucket_size = MAX_SIZE / 5;

    indices = (int *)calloc(MAX_SIZE, sizeof(int));

    for (i = 0; i < n; i++) {
        bucket = (arr[i].data / (bucket_size)) % (5);
        indices[bucket]++;
    }

    for (i = 0; i < 5; i++) {
        for (j = 0; j < indices[i]; j++) {
            temp = &arr[j + i * bucket_size];
            index = --indices[i];
            arr[index] = *temp;
        }
    }

    free(indices);
}

void printPerson(Person p) {
    printf("%s : %d\n", p.name, p.data);
}

int main() {
    clock_t start, end;
    int i;
    Person arr[MAX_SIZE];

    srand(time(NULL));

    for (i = 0; i < MAX_SIZE; i++) {
        strcpy(arr[i].name, "Suspect");
        arr[i].data = rand() % 100;
    }

    start = clock();
    bucketSort(arr, MAX_SIZE);
    end = clock();

    for (i = 0; i < MAX_SIZE; i++) {
        printPerson(arr[i]);
    }

    printf("\nTime Taken : %lf seconds\n",
           (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}