//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100000

void generate_random_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

void bubble_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                // Swap
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void print_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
        if ((i + 1) % 10 == 0) {
            printf("\n");
        }
    }
}

int main() {
    srand(time(0));  // Seed the random number generator

    printf("🌻 Welcome to the Cheerful Sorting Program! 🌻\n\n");

    int *data = malloc(ARRAY_SIZE * sizeof(int));
    if (data == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    printf("🎉 Generating random array of integers... 🎉\n");
    generate_random_array(data, ARRAY_SIZE);
    
    printf("📊 Here are the first 20 elements of the random array:\n");
    print_array(data, 20);
    
    printf("\n⏳ Sorting the array using bubble sort... ⏳\n");
    clock_t start = clock();
    bubble_sort(data, ARRAY_SIZE);
    clock_t end = clock();

    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("✅ Array sorted in %.2f seconds! 🎉\n", time_spent);

    printf("📈 Here are the first 20 elements of the sorted array:\n");
    print_array(data, 20);

    printf("\n🎈 Thank you for using the Cheerful Sorting Program! 🎈\n");

    free(data);  // Free the allocated memory
    return 0;
}