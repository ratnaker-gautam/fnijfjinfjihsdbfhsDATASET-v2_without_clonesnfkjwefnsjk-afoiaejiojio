//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10000

// Function prototypes
void bubble_sort(int arr[], int n);
void insertion_sort(int arr[], int n);
void merge_sort(int arr[], int l, int r);
void quick_sort(int arr[], int low, int high);
void copy_array(int src[], int dest[], int n);
void generate_random_array(int arr[], int n);
void print_array(int arr[], int n);
double benchmark(void (*sort_func)(int [], int), int arr[], int n);

int main() {
    srand(time(NULL)); // Seed for random number generation
    int array[SIZE]; 
    int choice;
    
    // Generate random array
    generate_random_array(array, SIZE);

    printf("Select a sorting algorithm to benchmark:\n");
    printf("1. Bubble Sort\n");
    printf("2. Insertion Sort\n");
    printf("3. Merge Sort\n");
    printf("4. Quick Sort\n");
    printf("Enter your choice (1-4): ");
    scanf("%d", &choice);
    
    double time_taken = 0.0;

    switch (choice) {
        case 1: 
            time_taken = benchmark(bubble_sort, array, SIZE);
            printf("Bubble Sort took %f seconds to sort %d elements.\n", time_taken, SIZE);
            break;
        case 2: 
            time_taken = benchmark(insertion_sort, array, SIZE);
            printf("Insertion Sort took %f seconds to sort %d elements.\n", time_taken, SIZE);
            break;
        case 3: 
            time_taken = benchmark(merge_sort, array, SIZE);
            printf("Merge Sort took %f seconds to sort %d elements.\n", time_taken, SIZE);
            break;
        case 4: 
            time_taken = benchmark(quick_sort, array, SIZE);
            printf("Quick Sort took %f seconds to sort %d elements.\n", time_taken, SIZE);
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }

    return 0;
}

void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void insertion_sort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void merge(int arr[], int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;
    
    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    i = 0; 
    j = 0; 
    k = l; 
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

void merge_sort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_sort(arr, l, m);
        merge_sort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j < high; j++) {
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

void generate_random_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000;
    }
}

double benchmark(void (*sort_func)(int [], int), int arr[], int n) {
    int *copy = (int *)malloc(n * sizeof(int));
    copy_array(arr, copy, n);

    clock_t start = clock();
    sort_func(copy, n);
    clock_t end = clock();

    free(copy);
    return (double)(end - start) / CLOCKS_PER_SEC;
}

void copy_array(int src[], int dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}