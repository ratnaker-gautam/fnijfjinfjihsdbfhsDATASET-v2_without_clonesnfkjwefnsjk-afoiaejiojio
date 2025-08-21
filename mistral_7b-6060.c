//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define HAPPY_SIZE 100
#define ELEMENT_NOT_FOUND -1

typedef struct {
    int key;
    char name[20];
} HappyElement;

void happyPrint(HappyElement e) {
    printf("%d %s\n", e.key, e.name);
}

int happyBinarySearch(HappyElement arr[], int low, int high, int key) {
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid].key == key) {
            return mid;
        } else if (arr[mid].key < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ELEMENT_NOT_FOUND;
}

int main() {
    HappyElement happyArr[HAPPY_SIZE];
    int i;

    printf("Initializing happy elements...\n");
    for (i = 0; i < HAPPY_SIZE; i++) {
        happyArr[i].key = i + 1;
        sprintf(happyArr[i].name, "Happy %d", i + 1);
    }

    int searchKey = 32;
    int index = happyBinarySearch(happyArr, 0, HAPPY_SIZE - 1, searchKey);

    if (index == ELEMENT_NOT_FOUND) {
        printf("Search key %d not found in the happy array :(\n", searchKey);
    } else {
        printf("Search key %d found at index %d in the happy array :D\n", searchKey, index);
        happyPrint(happyArr[index]);
    }

    return 0;
}