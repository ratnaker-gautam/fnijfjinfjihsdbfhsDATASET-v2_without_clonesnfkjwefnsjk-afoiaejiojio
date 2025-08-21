//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char *data;
    int size;
} String;

String createString(char *str) {
    int len = strlen(str);
    String s = {str, len};
    return s;
}

int compareStrings(String a, String b) {
    int i = 0;
    while (i < a.size && i < b.size && a.data[i] == b.data[i]) {
        i++;
    }
    return i;
}

int search(String *arr, int size, String target) {
    int left = 0;
    int right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = compareStrings(arr[mid], target);
        if (cmp == target.size) {
            return mid;
        } else if (cmp < target.size) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    String arr[] = {createString("hello"), createString("world"), createString("testing"), createString("algorithm")};
    int size = sizeof(arr) / sizeof(arr[0]);
    String target = createString("algorithm");
    int index = search(arr, size, target);
    if (index == -1) {
        printf("Element not found\n");
    } else {
        printf("Element found at index %d\n", index);
    }
    return 0;
}