//Falcon2-11B DATASET v1.0 Category: File handling ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

int main() {
    int arr[MAX_SIZE];
    int n, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    for (i = 0; i < n; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &arr[i]);
    }

    write_array(arr, n);

    return 0;
}

void write_array(int* arr, int n) {
    FILE* fp = fopen("array.txt", "w");
    if (fp == NULL) {
        printf("Error opening file\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d\n", arr[i]);
    }

    fclose(fp);
}

int read_array(int* arr, int* n) {
    int i, max = 0;

    FILE* fp = fopen("array.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 0;
    }

    for (i = 0; i < MAX_SIZE; i++) {
        fscanf(fp, "%d", &arr[i]);
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    *n = i;

    fclose(fp);

    return max;
}