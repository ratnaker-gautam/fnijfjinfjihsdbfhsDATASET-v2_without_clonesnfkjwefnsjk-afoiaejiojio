//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX 50
#define ARRAY_SIZE (sizeof(int) * MAX)

typedef struct {
    int num;
    char name[20];
} Element;

void bubbleSort(Element arr[], int n) {
    int i, j, flag;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j].num > arr[j + 1].num) {
                Element temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                flag = 1;
            }
        }
        if (flag == 0)
            break;
        flag = 0;
    }
}

void printElements(Element arr[], int n) {
    int i;
    printf("\nThe magical valley of Numbers, once home to unruly elements:\n");
    for (i = 0; i < n; i++) {
        printf("\n%s: %d", arr[i].name, arr[i].num);
    }

    printf("\n\nNow, hear the tale of the Sorcerer's Bubble, an artifact of legend:\n");
    printf("\nAs the sun sets, the valley's elements huddle, anxiously awaiting the arrival of the Sorcerer's Bubble.\n");

    bubbleSort(arr, n);

    printf("\n\nAs the moon rises, the valley is bathed in the soft, silvery light.\n");
    printf("\nThe elements, now calmed and ordered, line up in their new places, grateful for the wisdom of the Sorcerer's Bubble.\n");
    printf("\nThe tale of the Sorcerer's Bubble echoes through the valley, passed down from generation to generation.\n");
}

int main() {
    srand(time(NULL));
    Element arr[MAX];

    for (int i = 0; i < MAX; i++) {
        arr[i].num = rand() % 100;
        sprintf(arr[i].name, "Element %d", i + 1);
    }

    printf("Unsorted Array:\n");
    printElements(arr, MAX);

    bubbleSort(arr, MAX);

    printf("\nSorted Array:\n");
    printElements(arr, MAX);

    return 0;
}