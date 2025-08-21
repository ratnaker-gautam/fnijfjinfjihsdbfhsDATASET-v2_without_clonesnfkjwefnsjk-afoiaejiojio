//Falcon-180B DATASET v1.0 Category: Sorting ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000000

int numbers[MAX_NUMBERS];
int num_elements = 0;

void generate_random_numbers() {
    srand(time(NULL));
    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100;
        if (num_elements == MAX_NUMBERS - 1) {
            break;
        }
        num_elements++;
    }
}

void print_numbers() {
    for (int i = 0; i < num_elements; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return (i + 1);
}

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int main() {
    generate_random_numbers();
    print_numbers();

    quick_sort(numbers, 0, num_elements - 1);

    printf("Sorted array: ");
    for (int i = 0; i < num_elements; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    return 0;
}