//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    int freq;
} Node;

void init(Node* arr) {
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].data = -1;
        arr[i].freq = 0;
    }
}

void insert(Node* arr, int data) {
    for (int i = 0; i < MAX_SIZE; i++) {
        if (arr[i].data == -1) {
            arr[i].data = data;
            arr[i].freq = 1;
            return;
        }
    }
}

void display(Node* arr) {
    for (int i = 0; i < MAX_SIZE; i++) {
        if (arr[i].data!= -1) {
            printf("%d -> %d\n", arr[i].data, arr[i].freq);
        }
    }
}

int main() {
    srand(time(NULL));
    Node arr[MAX_SIZE];
    init(arr);

    int n = rand() % 10 + 1;
    int data;

    for (int i = 0; i < n; i++) {
        data = rand() % 100;
        insert(arr, data);
    }

    printf("Linked List:\n");
    display(arr);

    return 0;
}