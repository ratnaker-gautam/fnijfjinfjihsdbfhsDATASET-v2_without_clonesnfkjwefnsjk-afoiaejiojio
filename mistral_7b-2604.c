//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct number {
    int value;
    struct number* next;
} Number;

Number* read_numbers_from_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    Number* first = NULL;
    Number* last = NULL;

    bool number_encountered = false;
    char buffer[128];

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        Number* new_number = (Number*) malloc(sizeof(Number));

        int i = 0;
        for (; isdigit(buffer[i]); i++) {
            new_number->value = new_number->value * 10 + (buffer[i] - '0');
        }

        if (first == NULL) {
            first = last = new_number;
        } else {
            last->next = new_number;
            last = new_number;
        }

        number_encountered = true;
    }

    fclose(file);

    if (!number_encountered) {
        free_linked_list(first);
        perror("Error reading file");
        exit(EXIT_FAILURE);
    }

    return first;
}

void free_linked_list(Number* first) {
    Number* current = first;
    Number* next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

int sum_numbers_in_linked_list(Number* first) {
    int sum = 0;
    Number* current = first;

    while (current != NULL) {
        sum += current->value;
        current = current->next;
    }

    return sum;
}

int main() {
    Number* numbers = read_numbers_from_file("data.txt");
    int sum = sum_numbers_in_linked_list(numbers);

    printf("The magical sum of the numbers in the file is: %d\n", sum);

    free_linked_list(numbers);

    return EXIT_SUCCESS;
}