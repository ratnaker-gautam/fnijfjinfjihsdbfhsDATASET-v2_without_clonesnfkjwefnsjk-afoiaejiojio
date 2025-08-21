//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_STR_LEN 100
#define MAX_DATA_SET_SIZE 1000

typedef struct {
    char name[MAX_STR_LEN];
    int age;
    int income;
    bool is_student;
} person_t;

typedef struct {
    person_t *data;
    int size;
} data_set_t;

data_set_t *read_data_set(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    data_set_t *data_set = malloc(sizeof(data_set_t));
    if (data_set == NULL) {
        perror("Error allocating memory for data set");
        fclose(fp);
        return NULL;
    }

    data_set->data = malloc(sizeof(person_t) * MAX_DATA_SET_SIZE);
    if (data_set->data == NULL) {
        perror("Error allocating memory for data");
        free(data_set);
        fclose(fp);
        return NULL;
    }

    int i = 0;
    while (fscanf(fp, "%s %d %d %d",
                  data_set->data[i].name,
                  &data_set->data[i].age,
                  &data_set->data[i].income,
                  &data_set->data[i].is_student) != EOF) {
        i++;
    }

    data_set->size = i;

    fclose(fp);

    return data_set;
}

void free_data_set(data_set_t *data_set) {
    if (data_set != NULL) {
        if (data_set->data != NULL) {
            free(data_set->data);
        }
        free(data_set);
    }
}

void print_data_set(data_set_t *data_set) {
    for (int i = 0; i < data_set->size; i++) {
        printf("%s %d %d %d\n",
               data_set->data[i].name,
               data_set->data[i].age,
               data_set->data[i].income,
               data_set->data[i].is_student);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return EXIT_FAILURE;
    }

    data_set_t *data_set = read_data_set(argv[1]);
    if (data_set == NULL) {
        return EXIT_FAILURE;
    }

    print_data_set(data_set);

    free_data_set(data_set);

    return EXIT_SUCCESS;
}