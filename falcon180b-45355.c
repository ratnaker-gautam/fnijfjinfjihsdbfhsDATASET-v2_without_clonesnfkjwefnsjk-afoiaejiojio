//Falcon-180B DATASET v1.0 Category: Data mining ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_DATA_SIZE 10000
#define MAX_STRING_SIZE 100

struct Data {
    int id;
    char name[MAX_STRING_SIZE];
    int age;
    float salary;
};

void generateRandomData(struct Data* data, int size) {
    srand(time(0));
    for (int i = 0; i < size; i++) {
        data[i].id = rand() % 100000;
        strcpy(data[i].name, "Name ");
        data[i].age = rand() % 100;
        data[i].salary = rand() % 1000;
    }
}

void printData(struct Data* data, int size) {
    for (int i = 0; i < size; i++) {
        printf("ID: %d, Name: %s, Age: %d, Salary: %f\n", data[i].id, data[i].name, data[i].age, data[i].salary);
    }
}

void sortDataByAge(struct Data* data, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (data[i].age > data[j].age) {
                struct Data temp = data[i];
                data[i] = data[j];
                data[j] = temp;
            }
        }
    }
}

void calculateAverageSalary(struct Data* data, int size) {
    float sum = 0;
    for (int i = 0; i < size; i++) {
        sum += data[i].salary;
    }
    printf("Average Salary: %f\n", sum / size);
}

int main() {
    struct Data data[MAX_DATA_SIZE];
    int size = rand() % MAX_DATA_SIZE + 1;

    generateRandomData(data, size);
    printf("Random Data:\n");
    printData(data, size);

    sortDataByAge(data, size);
    printf("\nSorted by Age:\n");
    printData(data, size);

    calculateAverageSalary(data, size);

    return 0;
}