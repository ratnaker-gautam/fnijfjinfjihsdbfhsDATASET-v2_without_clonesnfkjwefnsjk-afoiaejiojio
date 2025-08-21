//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 1000000

typedef struct {
    char name[50];
    int age;
} Person;

void strcat_func(char *dest, const char *src) {
    int len1 = strlen(dest);
    int len2 = strlen(src);
    dest[len1 + len2] = '\0';
    strcat(dest, src);
}

int main() {
    clock_t start, end;
    double time_spent;

    Person people[N];

    for (int i = 0; i < N; i++) {
        sprintf(people[i].name, "Suspect %d", i + 1);
        people[i].age = i;
    }

    start = clock();

    for (int i = 0; i < N; i++) {
        char name1[50];
        char name2[50];
        strcpy(name1, people[i].name);
        strcpy(name2, " is not a killer.");
        char temp[100];

        strcat_func(name1, name2);
        strcpy(people[i].name, name1);
    }

    end = clock();
    time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Time spent: %.12fs\n", time_spent);

    free(people);

    return 0;
}