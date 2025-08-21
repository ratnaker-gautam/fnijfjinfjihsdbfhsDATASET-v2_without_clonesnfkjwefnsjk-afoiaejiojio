//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_ELEMENTS 100
#define WORD_LENGTH 50

typedef struct {
    int id;
    char name[WORD_LENGTH];
} Student;

void swap(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

bool is_integer(const char *str) {
    int i = 0;
    bool negative = false;

    if (*str == '-') {
        negative = true;
        i++;
    }

    for (; isdigit(str[i]); i++) {
        // empty
    }

    return negative || (i != 0);
}

void string_to_student(const char *line, Student *student) {
    sscanf(line, "%d%s", &(student->id), student->name);
}

void print_student(const Student *student) {
    printf("%d %s\n", student->id, student->name);
}

void bubble_sort(Student *students, int num_elements) {
    for (int i = 0; i < num_elements - 1; i++) {
        for (int j = 0; j < num_elements - i - 1; j++) {
            if (students[j].id > students[j + 1].id) {
                swap(&(students[j]), &(students[j + 1]));
            }
        }
    }
}

int main() {
    FILE *file;
    Student students[MAX_ELEMENTS];
    int num_elements = 0;

    srand(time(NULL));

    file = fopen("students.txt", "r");

    if (file == NULL) {
        printf("Could not open file.\n");
        return EXIT_FAILURE;
    }

    while (fgets(students[num_elements].name, WORD_LENGTH, file)) {
        num_elements++;
    }

    rewind(file);

    for (int i = 0; i < num_elements; i++) {
        fgets(students[i].name, WORD_LENGTH, file);
        sscanf(students[i].name, "%*s %d", &(students[i].id));
    }

    fclose(file);

    bubble_sort(students, num_elements);

    printf("Sorted students:\n");

    for (int i = 0; i < num_elements; i++) {
        print_student(&(students[i]));
    }

    return EXIT_SUCCESS;
}