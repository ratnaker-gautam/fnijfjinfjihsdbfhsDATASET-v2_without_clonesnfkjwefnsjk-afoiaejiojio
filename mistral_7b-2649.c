//MISTRAL-7B DATASET v1.0 Category: Data mining ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FIELDS 10
#define MAX_FIELD_LEN 50
#define MAX_LINES 1000

typedef struct {
    char name[MAX_FIELD_LEN];
    int age;
    float income;
    char gender;
} Customer;

void read_csv(FILE *fp, Customer data[MAX_LINES]) {
    int line = 0;
    char field[MAX_FIELD_LEN];
    char *token;

    while (fgets(field, sizeof(field), fp) && line < MAX_LINES) {
        Customer *customer = &data[line];
        char *token = strtok(field, ",");

        int field_num = 0;
        for (; token && field_num < MAX_FIELDS; field_num++) {
            strcpy(customer->name, token);
            token = strtok(NULL, ",");

            if (field_num == 1)
                customer->age = atoi(token);
            if (field_num == 2)
                customer->income = atof(token);
            if (field_num == 3)
                customer->gender = token[0];

            token = strtok(NULL, ",");
        }

        line++;
    }
}

void print_customers(Customer data[MAX_LINES], int num_customers) {
    printf("Name\tAge\tIncome\tGender\n");

    for (int i = 0; i < num_customers; i++) {
        printf("%s\t%d\t%.2f\t%c\n", data[i].name, data[i].age, data[i].income, data[i].gender);
    }
}

void calculate_stats(Customer data[MAX_LINES], int num_customers, float *avg_income, float *total_income) {
    *avg_income = 0;
    *total_income = 0;

    for (int i = 0; i < num_customers; i++) {
        (*total_income) += data[i].income;
        (*avg_income) += data[i].income / num_customers;
    }
}

int main() {
    FILE *fp;
    Customer data[MAX_LINES];

    fp = fopen("customers.csv", "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    int num_customers = 0;
    read_csv(fp, data);
    fclose(fp);

    print_customers(data, num_customers);

    float avg_income, total_income;
    calculate_stats(data, num_customers, &avg_income, &total_income);

    printf("\nAverage income: %.2f\n", avg_income);
    printf("Total income: %.2f\n", total_income);

    return 0;
}