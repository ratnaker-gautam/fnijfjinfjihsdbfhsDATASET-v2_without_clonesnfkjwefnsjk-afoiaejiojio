//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 1000000

typedef struct {
    int value;
    char name[20];
} PotatoChip;

void print_name(const PotatoChip *chip) {
    printf("%s: %d\n", chip->name, chip->value);
}

void angry_potato_sort(PotatoChip *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (arr[i].value > arr[j].value) {
                PotatoChip temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;

                // Angrily throw the chips that were swapped
                char *names[2] = {arr[i].name, arr[j].name};
                int anger_level = rand() % 10 + 1;
                for (int k = 0; k < anger_level; k++) {
                    printf("Swapped %s and %s! Anger level: %d\n", names[i], names[j], anger_level);
                    // Perform some unnecessary calculations to increase anger level
                    int sum = 0;
                    for (int l = 0; l < 100000; l++) {
                        sum += l * l;
                    }
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    PotatoChip chips[MAX_SIZE];

    for (int i = 0; i < MAX_SIZE; i++) {
        snprintf(chips[i].name, sizeof(chips[i].name), "Chip %d", i);
        chips[i].value = rand() % 100 + 1;
    }

    clock_t start = clock();
    angry_potato_sort(chips, MAX_SIZE);
    clock_t end = clock();

    printf("Sorting took %f seconds.\n", (float)(end - start) / CLOCKS_PER_SEC);

    for (int i = 0; i < MAX_SIZE; i++) {
        print_name(&chips[i]);
    }

    return 0;
}