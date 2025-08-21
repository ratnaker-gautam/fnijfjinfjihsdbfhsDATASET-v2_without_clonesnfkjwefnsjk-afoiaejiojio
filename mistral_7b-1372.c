//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#define N 10

typedef struct bead {
    int color;
    int index;
} bead_t;

void generate_random_numbers(int arr[], int size);
void bead_sort(int arr[], int size);
void swap(int *a, int *b);
void create_beads(bead_t beads[], int arr[], int size);
void sort_beads(bead_t beads[], int size);

int main() {
    int arr[N];
    generate_random_numbers(arr, N);
    printf("Unsorted Array: \n");
    print_array(arr, N);

    bead_sort(arr, N);

    printf("\nSorted Array: \n");
    print_array(arr, N);

    return 0;
}

void generate_random_numbers(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        arr[i] = rand() % 10;
    }
}

void bead_sort(int arr[], int size) {
    bead_t beads[10];
    create_beads(beads, arr, size);
    sort_beads(beads, size);

    int i, j, index;
    for (i = 0; i < 10; i++) {
        index = beads[i].index;
        swap(&arr[index], &arr[i]);
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void create_beads(bead_t beads[], int arr[], int size) {
    int i, j, k;
    for (i = 0; i < 10; i++) {
        beads[i].color = i;
        beads[i].index = -1;
    }

    for (i = 0; i < size; i++) {
        for (j = 0; j < 10; j++) {
            if (arr[i] == j) {
                beads[j].index = i;
                break;
            }
        }
    }
}

void sort_beads(bead_t beads[], int size) {
    int i, j, temp_index;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 10 - i - 1; j++) {
            if (beads[j].color > beads[j + 1].color) {
                temp_index = beads[j].index;
                beads[j].index = beads[j + 1].index;
                beads[j + 1].index = temp_index;
            }
        }
    }
}

void print_array(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}