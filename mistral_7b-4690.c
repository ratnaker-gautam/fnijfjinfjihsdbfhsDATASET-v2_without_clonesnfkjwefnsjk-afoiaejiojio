//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <time.h>

#define N 100000
#define LENGTH 50

typedef struct {
    char str[LENGTH];
    int len;
} String;

void generate_random_string(String* str) {
    for (int i = 0; i < LENGTH; ++i) {
        str->str[i] = 'a' + rand() % 26;
    }
    str->len = rand() % N + 1;
}

void print_string(String str) {
    printf("%.*s\n", str.len, str.str);
}

int main() {
    srand(time(NULL));
    String str1, str2;

    clock_t start, end;

    // Benchmarking strcat()
    printf("\nBenchmarking strcat():\n");
    generate_random_string(&str1);
    generate_random_string(&str2);
    start = clock();
    strcat(str1.str, str2.str);
    end = clock();
    printf("Time taken by strcat(): %lf microseconds\n",
        ((double)(end - start)) / CLOCKS_PER_SEC * 1000000);
    print_string(str1);

    // Benchmarking strncat()
    printf("\nBenchmarking strncat():\n");
    generate_random_string(&str1);
    generate_random_string(&str2);
    start = clock();
    strncat(str1.str, str2.str, LENGTH);
    end = clock();
    printf("Time taken by strncat(): %lf microseconds\n",
        ((double)(end - start)) / CLOCKS_PER_SEC * 1000000);
    print_string(str1);

    // Benchmarking strcpy()
    printf("\nBenchmarking strcpy():\n");
    generate_random_string(&str1);
    generate_random_string(&str2);
    start = clock();
    strcpy(str1.str, str2.str);
    end = clock();
    printf("Time taken by strcpy(): %lf microseconds\n",
        ((double)(end - start)) / CLOCKS_PER_SEC * 1000000);
    print_string(str1);

    // Benchmarking strncpy()
    printf("\nBenchmarking strncpy():\n");
    generate_random_string(&str1);
    generate_random_string(&str2);
    start = clock();
    strncpy(str1.str, str2.str, LENGTH);
    str1.str[LENGTH] = '\0';
    end = clock();
    printf("Time taken by strncpy(): %lf microseconds\n",
        ((double)(end - start)) / CLOCKS_PER_SEC * 1000000);
    print_string(str1);

    return 0;
}