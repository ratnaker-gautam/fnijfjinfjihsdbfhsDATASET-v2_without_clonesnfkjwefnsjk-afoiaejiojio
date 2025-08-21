//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STR_LEN 1024
#define MAX_ARRAY_SIZE 100

typedef struct {
    char name[MAX_STR_LEN];
    int age;
} person_t;

typedef struct {
    char day[MAX_STR_LEN];
    char month[MAX_STR_LEN];
    char year[MAX_STR_LEN];
} date_t;

void init_array(person_t arr[MAX_ARRAY_SIZE], int size) {
    int i;
    for (i = 0; i < size; i++) {
        arr[i].age = i % 2 == 0 ? 25 : 30;
        strcpy(arr[i].name, "Person ");
        strcat(arr[i].name, (i % 2 == 0) ? "A" : "B");
    }
}

void print_array(person_t arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d: %s %d\n", i, arr[i].name, arr[i].age);
    }
}

void get_date(date_t *date) {
    char day_input, month_input, year_input;
    int day, month, year;

    printf("Enter day (1-31): ");
    scanf("%d", &day_input);
    printf("Enter month (1-12): ");
    scanf("%d", &month_input);
    printf("Enter year (1900-2099): ");
    scanf("%d", &year_input);

    day = day_input;
    month = month_input;
    year = year_input;

    date->day[0] = day;
    date->month[0] = month;
    date->year[0] = year;
}

void print_date(date_t *date) {
    printf("Today is %d %s %d\n", date->day[0], date->month[0], date->year[0]);
}

int main() {
    person_t arr[MAX_ARRAY_SIZE];
    date_t date;
    int size = 5;

    init_array(arr, size);
    get_date(&date);
    print_array(arr, size);
    print_date(&date);

    return 0;
}