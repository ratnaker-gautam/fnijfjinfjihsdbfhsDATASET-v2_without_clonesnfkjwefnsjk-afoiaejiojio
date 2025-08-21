//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Define the structure of each element in the array
typedef struct {
    int value;
    int index;
    int color;
} Element;

// Function to initialize the array with random values
void initArray(Element* arr, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i].value = rand() % 100;
        arr[i].index = i;
        arr[i].color = rand() % 7;
    }
}

// Function to print the array in a colorful way
void printArray(Element* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("\033[1;%dm%d\033[0m ", arr[i].color + 30, arr[i].value);
    }
    printf("\n");
}

// Function to bubble sort the array based on value
void bubbleSort(Element* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j].value > arr[j + 1].value) {
                Element temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to sort the array based on color
void sortByColor(Element* arr, int size) {
    int red = 0, green = 0, blue = 0;
    for (int i = 0; i < size; i++) {
        switch (arr[i].color) {
            case 0:
                red++;
                break;
            case 1:
                green++;
                break;
            case 2:
                blue++;
                break;
            case 3:
                red++;
                green++;
                break;
            case 4:
                red++;
                blue++;
                break;
            case 5:
                green++;
                blue++;
                break;
            case 6:
                red++;
                green++;
                blue++;
                break;
        }
    }
    printf("Red: %d, Green: %d, Blue: %d\n", red, green, blue);
}

int main() {
    Element arr[MAX_SIZE];
    int size = rand() % MAX_SIZE + 1;
    initArray(arr, size);
    printf("Original Array:\n");
    printArray(arr, size);
    bubbleSort(arr, size);
    printf("Sorted by Value:\n");
    printArray(arr, size);
    sortByColor(arr, size);
    return 0;
}