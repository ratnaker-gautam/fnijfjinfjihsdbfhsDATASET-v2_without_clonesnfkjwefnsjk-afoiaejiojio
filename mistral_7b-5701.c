//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 10
#define TAG_SIZE 3

typedef struct {
    int value;
    char tag[TAG_SIZE];
} FuturisticElement;

void generate_tag(FuturisticElement* element) {
    time_t now = time(NULL);
    struct tm *ltm = localtime(&now);

    strftime(element->tag, TAG_SIZE, "%Y%m%d%H%M%S", ltm);
}

void print_element(FuturisticElement element) {
    printf("{ %d, %s } ", element.value, element.tag);
}

int compare(const void *a, const void *b) {
    FuturisticElement *elemA = (FuturisticElement*) a;
    FuturisticElement *elemB = (FuturisticElement*) b;

    if (elemA->value > elemB->value)
        return 1;
    else if (elemA->value < elemB->value)
        return -1;
    else {
        strcmp(elemA->tag, elemB->tag);
        if (strcmp(elemA->tag, elemB->tag) > 0)
            return 1;
        else
            return -1;
    }
}

int main() {
    FuturisticElement array[SIZE];

    srand(time(NULL));

    for (int i = 0; i < SIZE; i++) {
        array[i].value = rand() % 100;
        generate_tag(&array[i]);
    }

    qsort(array, SIZE, sizeof(FuturisticElement), compare);

    printf("Unsorted array:\n");
    for (int i = 0; i < SIZE; i++)
        print_element(array[i]);
    printf("\n");

    printf("Sorted array:\n");
    for (int i = 0; i < SIZE; i++)
        print_element(array[i]);
    printf("\n");

    return 0;
}