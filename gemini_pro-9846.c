//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/time.h>

typedef struct {
    char *description;
    double amount;
    time_t timestamp;
} expense_t;

typedef struct {
    size_t size;
    size_t capacity;
    expense_t *expenses;
} expense_list_t;

expense_list_t *expense_list_create(size_t initial_capacity) {
    expense_list_t *list = malloc(sizeof(expense_list_t));
    if (list == NULL) {
        return NULL;
    }

    list->size = 0;
    list->capacity = initial_capacity;
    list->expenses = malloc(sizeof(expense_t) * initial_capacity);
    if (list->expenses == NULL) {
        free(list);
        return NULL;
    }

    return list;
}

void expense_list_destroy(expense_list_t *list) {
    if (list == NULL) {
        return;
    }

    for (size_t i = 0; i < list->size; i++) {
        free(list->expenses[i].description);
    }
    free(list->expenses);
    free(list);
}

int expense_list_add(expense_list_t *list, const char *description, double amount) {
    if (list == NULL || description == NULL) {
        return -1;
    }

    if (list->size == list->capacity) {
        size_t new_capacity = list->capacity * 2;
        expense_t *new_expenses = realloc(list->expenses, sizeof(expense_t) * new_capacity);
        if (new_expenses == NULL) {
            return -1;
        }

        list->expenses = new_expenses;
        list->capacity = new_capacity;
    }

    size_t index = list->size++;
    list->expenses[index].description = strdup(description);
    list->expenses[index].amount = amount;
    list->expenses[index].timestamp = time(NULL);

    return 0;
}

int expense_list_remove(expense_list_t *list, size_t index) {
    if (list == NULL || index >= list->size) {
        return -1;
    }

    for (size_t i = index; i < list->size - 1; i++) {
        list->expenses[i] = list->expenses[i + 1];
    }
    list->size--;

    return 0;
}

expense_t *expense_list_get(expense_list_t *list, size_t index) {
    if (list == NULL || index >= list->size) {
        return NULL;
    }

    return &list->expenses[index];
}

int expense_list_save(expense_list_t *list, const char *filename) {
    if (list == NULL || filename == NULL) {
        return -1;
    }

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        return -1;
    }

    for (size_t i = 0; i < list->size; i++) {
        fprintf(file, "%s,%f,%ld\n", list->expenses[i].description, list->expenses[i].amount, list->expenses[i].timestamp);
    }

    fclose(file);

    return 0;
}

int expense_list_load(expense_list_t *list, const char *filename) {
    if (list == NULL || filename == NULL) {
        return -1;
    }

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), file) != NULL) {
        char *description = strtok(line, ",");
        double amount = atof(strtok(NULL, ","));
        time_t timestamp = atol(strtok(NULL, ","));

        expense_list_add(list, description, amount);
    }

    fclose(file);

    return 0;
}

int main(void) {
    expense_list_t *list = expense_list_create(10);
    if (list == NULL) {
        fprintf(stderr, "Error: Could not create expense list.\n");
        return EXIT_FAILURE;
    }

    expense_list_add(list, "Groceries", 100.00);
    expense_list_add(list, "Rent", 1200.00);
    expense_list_add(list, "Utilities", 200.00);
    expense_list_add(list, "Entertainment", 100.00);

    expense_list_save(list, "expenses.csv");

    expense_list_destroy(list);

    return EXIT_SUCCESS;
}