//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX 50

typedef struct {
    int value;
    char name[20];
} Flower;

void print_array(Flower arr[], int n) {
    int i;
    printf("\n-----------------------\n");
    printf("| Enchanted Garden      |\n");
    printf("|-----------------------|\n");
    for (i = 0; i < n; i++) {
        printf("| %12s : %5d |\n", arr[i].name, arr[i].value);
    }
    printf("|-----------------------|\n");
}

void bubbleSort(Flower arr[], int n) {
    int i, j, flag;
    for (i = 0; i < n - 1; i++) {
        flag = 0;
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j].value > arr[j + 1].value) {
                Flower temp = arr[j];
                strcpy(arr[j].name, arr[j + 1].name);
                strcpy(arr[j + 1].name, temp.name);
                int temp_val = arr[j].value;
                arr[j].value = arr[j + 1].value;
                arr[j + 1].value = temp_val;
                flag = 1;
            }
        }
        if (!flag)
            break;
    }
}

int main() {
    srand(time(NULL));
    Flower garden[MAX];

    int i;
    for (i = 0; i < MAX; i++) {
        garden[i].value = rand() % 50 + 1;
        sprintf(garden[i].name, "Flower%d", i + 1);
    }

    printf("\n-----------------------\n");
    printf("| Welcome to the Garden|\n");
    printf("|-----------------------|\n");
    print_array(garden, MAX);

    bubbleSort(garden, MAX);

    printf("\n-----------------------\n");
    printf("| After the Sorting    |\n");
    printf("|-----------------------|\n");
    print_array(garden, MAX);

    return 0;
}