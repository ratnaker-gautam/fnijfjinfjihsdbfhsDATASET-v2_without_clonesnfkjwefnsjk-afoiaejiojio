//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom types for data mining
typedef struct {
    char *name;
    int age;
    char *occupation;
} person_t;

typedef struct {
    char *name;
    int year;
    int sales;
} sales_t;

// Sample data for data mining
person_t people[] = {
    { "Alice", 25, "Software Engineer" },
    { "Bob", 30, "Doctor" },
    { "Carol", 22, "Teacher" },
    { "Dave", 28, "Accountant" },
    { "Eve", 35, "Lawyer" },
};

sales_t sales[] = {
    { "Alice", 2020, 1000 },
    { "Bob", 2020, 2000 },
    { "Carol", 2020, 3000 },
    { "Dave", 2020, 4000 },
    { "Eve", 2020, 5000 },
    { "Alice", 2021, 1500 },
    { "Bob", 2021, 2500 },
    { "Carol", 2021, 3500 },
    { "Dave", 2021, 4500 },
    { "Eve", 2021, 5500 },
};

// Function to compare two person structs by age
int compare_age(const void *a, const void *b) {
    person_t *p1 = (person_t *)a;
    person_t *p2 = (person_t *)b;
    return p1->age - p2->age;
}

// Function to find the top salesman for a given year
sales_t *find_top_salesman(int year) {
    sales_t *top = NULL;
    int max_sales = 0;
    for (int i = 0; i < (sizeof(sales) / sizeof(sales[0])); i++) {
        if (sales[i].year == year && sales[i].sales > max_sales) {
            top = &sales[i];
            max_sales = sales[i].sales;
        }
    }
    return top;
}

int main() {
    // Sort the people array by age
    qsort(people, (sizeof(people) / sizeof(people[0])), sizeof(person_t), compare_age);

    // Print the sorted people array
    for (int i = 0; i < (sizeof(people) / sizeof(people[0])); i++) {
        printf("Name: %s, Age: %d, Occupation: %s\n", people[i].name, people[i].age, people[i].occupation);
    }

    // Find the top salesman for the year 2020
    sales_t *top_salesman = find_top_salesman(2020);

    // Print the name of the top salesman for the year 2020
    printf("Top salesman in 2020: %s\n", top_salesman->name);

    return 0;
}