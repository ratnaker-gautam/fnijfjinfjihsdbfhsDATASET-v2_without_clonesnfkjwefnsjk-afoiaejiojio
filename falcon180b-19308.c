//Falcon-180B DATASET v1.0 Category: Sorting ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    int index;
} Element;

void swap(Element* a, Element* b) {
    int temp = a->data;
    a->data = b->data;
    b->data = temp;
    
    temp = a->index;
    a->index = b->index;
    b->index = temp;
}

int partition(Element arr[], int low, int high) {
    int pivot = arr[(low + high) / 2].data;
    Element temp = arr[(low + high) / 2];
    
    arr[(low + high) / 2] = arr[high];
    arr[high] = temp;
    
    int i = low - 1;
    
    for(int j = low; j < high; j++) {
        if(arr[j].data <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    
    swap(&arr[i + 1], &arr[high]);
    
    return i + 1;
}

void quicksort(Element arr[], int low, int high) {
    if(low < high) {
        int pi = partition(arr, low, high);
        
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

void print_array(Element arr[], int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    
    Element arr[MAX_SIZE];
    
    for(int i = 0; i < MAX_SIZE; i++) {
        arr[i].data = rand() % 100;
        arr[i].index = i;
    }
    
    quicksort(arr, 0, MAX_SIZE - 1);
    
    printf("Sorted array:\n");
    print_array(arr, MAX_SIZE);
    
    return 0;
}