//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define ARRAY_SIZE 10
#define FILENAME "sorted.txt"

typedef struct {
    int value;
    char name[20];
} Person;

void bubbleSort(Person arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j].value > arr[j + 1].value) {
                temp = arr[j].value;
                arr[j].value = arr[j + 1].value;
                arr[j + 1].value = temp;
                strcpy(temp, arr[j].name);
                strcpy(arr[j].name, arr[j + 1].name);
                strcpy(arr[j + 1].name, temp);
            }
        }
    }
}

int main() {
    Person arr[ARRAY_SIZE];
    int i;

    printf("Creating array elements with names and values...\n");
    for (i = 0; i < ARRAY_SIZE; i++) {
        sprintf(arr[i].name, "Person%d", i + 1);
        arr[i].value = rand() % 100;
        printf("Created Person %s with value %d\n", arr[i].name, arr[i].value);
    }

    printf("\nBubble sorting started...\n");
    bubbleSort(arr, ARRAY_SIZE);
    printf("\nBubble sorting completed!\n");

    printf("\nWriting sorted array to file %s...\n", FILENAME);
    int fd = open(FILENAME, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    for (i = 0; i < ARRAY_SIZE; i++) {
        char line[100];
        sprintf(line, "%s:%d\n", arr[i].name, arr[i].value);
        write(fd, line, strlen(line));
    }
    close(fd);

    printf("\nSorted array written to file %s successfully!\n", FILENAME);

    return 0;
}