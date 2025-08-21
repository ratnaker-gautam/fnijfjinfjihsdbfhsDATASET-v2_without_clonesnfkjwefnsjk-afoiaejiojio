//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_SIZE 100
#define COLOR_SIZE 10

typedef struct {
    int data;
    char color[COLOR_SIZE];
} Element;

void set_color(Element* arr, int index) {
    switch (index % 6) {
        case 0: strcpy(arr[index].color, "\033[31m"); break;
        case 1: strcpy(arr[index].color, "\033[32m"); break;
        case 2: strcpy(arr[index].color, "\033[33m"); break;
        case 3: strcpy(arr[index].color, "\033[34m"); break;
        case 4: strcpy(arr[index].color, "\033[35m"); break;
        case 5: strcpy(arr[index].color, "\033[36m"); break;
    }
}

void print_element(Element e) {
    printf("%s%d%s ", e.color, e.data, "\033[0m");
}

void bubble_sort(Element* arr) {
    int n = 0;
    bool swapped = true;
    Element temp;

    printf("\nStarting Bubbly Rainbow Sorting...\n");

    for (n = MAX_SIZE; n > 0; --n) {
        swapped = false;

        for (int i = 0; i < n - 1; ++i) {
            if (arr[i].data > arr[i + 1].data) {
                swapped = true;

                temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;

                set_color(arr, i);
                set_color(arr, i + 1);

                printf("\nSwapped %d and %d\n", arr[i].data, arr[i + 1].data);
                print_element(arr[i]);
                print_element(arr[i + 1]);
                printf("\n");
            }
        }

        if (!swapped) {
            break;
        }

        printf("\n--------------------\n");
    }

    printf("\nBubbly Rainbow Sort Completed!\n");
}

int main() {
    srand(time(NULL));

    Element arr[MAX_SIZE];

    for (int i = 0; i < MAX_SIZE; ++i) {
        arr[i].data = rand() % 100;
        set_color(arr, i);
    }

    bubble_sort(arr);

    return 0;
}