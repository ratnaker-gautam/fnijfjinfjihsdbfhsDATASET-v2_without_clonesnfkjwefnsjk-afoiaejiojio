//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

/*
 * Benchmarking function
 */
double benchmark(void (*func)(void), char *name, int repeats)
{
    clock_t start, end;
    double total_time = 0.0;

    for (int i = 0; i < repeats; i++)
    {
        start = clock();
        func();
        end = clock();
        total_time += (double)(end - start) / CLOCKS_PER_SEC;
    }

    printf("Benchmark results for %s:\n", name);
    printf("  Total time: %.6f seconds\n", total_time);
    printf("  Average time per iteration: %.6f seconds\n", total_time / repeats);

    return total_time;
}

/*
 * Function to be benchmarked
 */
void test_function(void)
{
    int i, j, k;

    for (i = 0; i < 10000; i++)
    {
        for (j = 0; j < 10000; j++)
        {
            k += i * j;
        }
    }
}

int main(void)
{
    int i, j, k;

    benchmark(test_function, "Test Function", 100);

    return 0;
}