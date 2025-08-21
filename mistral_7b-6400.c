//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <time.h>

#define N 100000

void strcat_custom(char *dest, const char *src) {
    int i = 0, j = 0;

    while (dest[i] != '\0') i++;

    while (src[j] != '\0') {
        dest[i + j] = src[j];
        j++;
    }

    dest[i + j] = '\0';
}

int main() {
    clock_t start, end;
    double elapsed_time;

    char str1[N], str2[N], str3[2 * N];

    for (int i = 0; i < N; i++) {
        str1[i] = 'a' + (i % 26);
        str2[i] = 'a' + (i % 26);
    }

    start = clock();

    for (int i = 0; i < N; i++) {
        strcat(str3, str1);
        strcpy(str1, str2);
        strcpy(str2, str3);
    }

    end = clock();

    elapsed_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time elapsed using standard library functions: %.16f seconds\n", elapsed_time);

    start = clock();

    for (int i = 0; i < N; i++) {
        strcpy(str1, str2);
        strcat_custom(str3, str1);
    }

    end = clock();

    elapsed_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time elapsed using custom strcat function: %.16f seconds\n", elapsed_time);

    return 0;
}