//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

typedef struct {
    int arr[MAX_SIZE];
    int len;
} Array;

void print_array(Array a) {
    int i;
    for (i = 0; i < a.len; i++) {
        printf("%d ", a.arr[i]);
    }
    printf("\n");
}

void shift_left(Array *a) {
    int i, j;
    int temp = a->arr[0];
    for (i = 0; i < a->len - 1; i++) {
        a->arr[i] = a->arr[i + 1];
    }
    a->arr[a->len - 1] = temp;
    a->len++;
}

void bubble_sort(Array *a) {
    int i, j, temp;
    for (i = 0; i < a->len - 1; i++) {
        for (j = 0; j < a->len - i - 1; j++) {
            if (a->arr[j] > a->arr[j + 1]) {
                temp = a->arr[j];
                a->arr[j] = a->arr[j + 1];
                a->arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    Array a = {0};
    int i, num;
    char str[MAX_SIZE];

    while (1) {
        printf("Enter numbers separated by spaces or 'done' to sort: ");
        fgets(str, MAX_SIZE, stdin);

        if (str[0] == 'd' && str[1] == 'o' && str[2] == 'n' && str[3] == 'e') {
            break;
        }

        for (i = 0; i < strlen(str) && i < MAX_SIZE - a.len; i++) {
            if (isdigit(str[i])) {
                num = str[i] - '0';
                a.arr[a.len++] = num;
            }
        }

        printf("Array: ");
        print_array(a);

        shift_left(&a);

        printf("Shifted left: ");
        print_array(a);

        bubble_sort(&a);

        printf("Sorted: ");
        print_array(a);
    }

    return 0;
}