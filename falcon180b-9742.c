//Falcon-180B DATASET v1.0 Category: Sorting ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int data;
    char name[20];
} student;

void swap(student* a, student* b) {
    student temp = *a;
    *a = *b;
    *b = temp;
}

int compare(const void* a, const void* b) {
    student* s1 = (student*)a;
    student* s2 = (student*)b;
    if (s1->data > s2->data)
        return 1;
    else if (s1->data < s2->data)
        return -1;
    else
        return 0;
}

int main() {
    int n;
    student arr[MAX_SIZE];

    // generate random data
    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].data = rand() % 100;
        sprintf(arr[i].name, "Student %d", i + 1);
    }

    // prompt user for sorting method
    printf("Enter sorting method (1 for ascending, 2 for descending): ");
    scanf("%d", &n);

    // sort array
    qsort(arr, MAX_SIZE, sizeof(student), compare);

    // print sorted array
    printf("\nSorted array:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%s %d\n", arr[i].name, arr[i].data);
    }

    return 0;
}