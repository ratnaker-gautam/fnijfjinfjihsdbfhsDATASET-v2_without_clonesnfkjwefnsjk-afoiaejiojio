//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
    char name[20];
} Element;

void print_array(Element arr[], int size) {
    printf("The magical array before sorting:\n");
    for (int i = 0; i < size; ++i) {
        printf("%s: %d\n", arr[i].name, arr[i].value);
    }
}

void generate_names(Element arr[], int size) {
    for (int i = 0; i < size; ++i) {
        sprintf(arr[i].name, "Mr. %dBones", i + 1);
    }
}

void laugh(void) {
    printf("Hehehe...\n");
    usleep(300000);
}

int main(void) {
    srand(time(NULL));

    Element array[MAX_SIZE];

    generate_names(array, MAX_SIZE);
    print_array(array, MAX_SIZE);

    for (int i = 0; i < MAX_SIZE; ++i) {
        int random_index = rand() % MAX_SIZE;
        int temp = array[i].value;
        array[i].value = array[random_index].value;
        array[random_index].value = temp;

        laugh();
    }

    print_array(array, MAX_SIZE);

    return 0;
}