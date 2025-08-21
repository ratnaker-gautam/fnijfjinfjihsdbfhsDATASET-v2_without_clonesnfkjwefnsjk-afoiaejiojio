//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int num;
    double star_brightness;
} Star;

void print_stars(Star arr[], int n);
void bubble_sort(Star arr[], int n);

int main() {
    Star stars[SIZE];
    int i;

    srand(time(NULL));

    for (i = 0; i < SIZE; i++) {
        stars[i].num = rand() % 100 + 1;
        stars[i].star_brightness = (double) rand() / RAND_MAX;
    }

    printf("Unsorted Stars:\n");
    print_stars(stars, SIZE);

    bubble_sort(stars, SIZE);

    printf("\nSorted Stars:\n");
    print_stars(stars, SIZE);

    return 0;
}

void print_stars(Star arr[], int n) {
    int i;

    for (i = 0; i < n; i++) {
        printf("Star %d: Number = %d, Star Brightness = %.2f\n", i + 1, arr[i].num, arr[i].star_brightness);
    }
}

void bubble_sort(Star arr[], int n) {
    int i, j, temp_num, temp_brightness;
    double temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j].num > arr[j + 1].num) {
                temp_num = arr[j].num;
                arr[j].num = arr[j + 1].num;
                arr[j + 1].num = temp_num;

                temp = arr[j].star_brightness;
                arr[j].star_brightness = arr[j + 1].star_brightness;
                arr[j + 1].star_brightness = temp;
            }
        }
    }
}