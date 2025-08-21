//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 1000 // Maximum number of elements in the array
#define MAX_NAME_LEN 50 // Maximum length of each element's name

typedef struct {
    char name[MAX_NAME_LEN]; // Name of the element
    int value; // Value of the element
} element;

element arr[MAX_ELEMENTS]; // Array to store the elements
int num_elements; // Number of elements in the array

void read_elements(FILE *file) {
    char line[MAX_NAME_LEN];
    fgets(line, MAX_NAME_LEN, file); // Read the first line (number of elements)
    num_elements = atoi(line);

    for (int i = 0; i < num_elements; i++) {
        fgets(line, MAX_NAME_LEN, file); // Read the name of the element
        strcpy(arr[i].name, line);

        fgets(line, MAX_NAME_LEN, file); // Read the value of the element
        arr[i].value = atoi(line);
    }
}

void write_elements(FILE *file) {
    fprintf(file, "%d\n", num_elements); // Write the number of elements

    for (int i = 0; i < num_elements; i++) {
        fprintf(file, "%s\n", arr[i].name); // Write the name of the element
        fprintf(file, "%d\n", arr[i].value); // Write the value of the element
    }
}

void sort_elements(int (*compar)(const void *, const void *)) {
    qsort(arr, num_elements, sizeof(element), compar);
}

int compare_name(const void *a, const void *b) {
    return strcmp((*(element *)a).name, (*(element *)b).name);
}

int compare_value(const void *a, const void *b) {
    return (*(element *)a).value - (*(element *)b).value;
}

void print_elements() {
    for (int i = 0; i < num_elements; i++) {
        printf("%s: %d\n", arr[i].name, arr[i].value);
    }
}

int main() {
    FILE *file;
    file = fopen("elements.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    read_elements(file);
    fclose(file);

    sort_elements(compare_name);
    print_elements();

    sort_elements(compare_value);
    print_elements();

    return 0;
}