//MISTRAL-7B DATASET v1.0 Category: Recursive ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

void reverse(char *str, int start, int end);
void print_array(int arr[], int size);

int main() {
    char str[MAX_LEN];
    printf("Enter a string: ");
    scanf("%s", str);
    reverse(str, 0, strlen(str) - 1);
    printf("Reversed string: %s\n", str);

    int arr[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    printf("Original array: ");
    print_array(arr, 10);

    int i = 0;
    if (arr[0] % 2 == 0) {
        i = 1;
    }

    int temp[i + 1];
    for (int j = 0; j <= i; j++) {
        temp[j] = arr[j];
    }

    reverse_array(arr, 0, i - 1);

    printf("Reversed array: ");
    print_array(arr, 10);

    return 0;
}

void reverse(char *str, int start, int end) {
    if (start >= end) {
        return;
    }

    char temp = str[start];
    str[start] = str[end];
    str[end] = temp;

    reverse(str, start + 1, end - 1);
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void reverse_array(int arr[], int start, int end) {
    if (start >= end) {
        return;
    }

    int temp = arr[start];
    arr[start] = arr[end];
    arr[end] = temp;

    reverse_array(arr, start + 1, end - 1);
}