//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 100
#define TABLE_SIZE 10

typedef struct {
    int id;
    char name[MAX_SIZE];
    float gpa;
} Student;

void generate_random_students(Student students[], int size);
void print_table(Student students[], int size);

int main(void) {
    Student students[TABLE_SIZE];
    srand(time(NULL));

    puts("Welcome to the Mysterious Student Database!");

    generate_random_students(students, TABLE_SIZE);
    puts("\nYour student database has been generated.\n");
    print_table(students, TABLE_SIZE);

    return 0;
}

void generate_random_students(Student students[], int size) {
    for (int i = 0; i < size; i++) {
        students[i].id = rand() % 100 + 1;
        students[i].gpa = (float) rand() / RAND_MAX;

        strcpy(students[i].name, "Student");
        strcat(students[i].name, itoa(students[i].id, NULL, 10));

        for (int j = 0; j < i; j++) {
            if (students[i].id == students[j].id) {
                i--;
                break;
            }
        }
    }
}

void print_table(Student students[], int size) {
    printf("\n%-5s %-20s %-10s\n", "ID", "Name", "GPA");
    printf("--------------------------------------------------\n");

    for (int i = 0; i < size; i++) {
        printf("%-5d %-20s %-10.2f\n", students[i].id, students[i].name, students[i].gpa);
    }
}

int itoa(int num, char *str, int base) {
    int i = 0, sign;

    if (num < 0) {
        sign = 1;
        num = -num;
    } else {
        sign = 0;
    }

    str[i++] = '0' + num % base;
    num /= base;

    while (num) {
        str[i++] = '0' + num % base;
        num /= base;
    }

    if (sign) str[i++] = '-';

    str[i] = '\0';

    for (int j = 0; j < i / 2; j++) {
        char temp = str[j];
        str[j] = str[i - j - 1];
        str[i - j - 1] = temp;
    }

    return i;
}