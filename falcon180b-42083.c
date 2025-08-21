//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define TRUE 1
#define FALSE 0
#define MAX 100

typedef struct {
    char name[20];
    float celsius;
    float fahrenheit;
} person;

void addPerson(person *list, int *size, char name[], float celsius, float fahrenheit) {
    if (*size >= MAX) {
        printf("Error: List is full.\n");
        return;
    }

    strcpy(list[*size].name, name);
    list[*size].celsius = celsius;
    list[*size].fahrenheit = fahrenheit;

    (*size)++;
}

void displayList(person list[], int size) {
    printf("Name\tCelsius\tFahrenheit\n");

    for (int i = 0; i < size; i++) {
        printf("%s\t%.2f\t%.2f\n", list[i].name, list[i].celsius, list[i].fahrenheit);
    }
}

void convertAll(person list[], int size, char unit[]) {
    if (strcmp(unit, "C") == 0) {
        for (int i = 0; i < size; i++) {
            list[i].fahrenheit = (list[i].celsius * 9/5) + 32;
        }
    } else if (strcmp(unit, "F") == 0) {
        for (int i = 0; i < size; i++) {
            list[i].celsius = (list[i].fahrenheit - 32) * 5/9;
        }
    } else {
        printf("Invalid unit.\n");
        return;
    }
}

int main() {
    person list[MAX];
    int size = 0;

    addPerson(list, &size, "John", 25.5, 77.9);
    addPerson(list, &size, "Jane", -5.5, 41.7);

    displayList(list, size);

    convertAll(list, size, "F");

    displayList(list, size);

    return 0;
}