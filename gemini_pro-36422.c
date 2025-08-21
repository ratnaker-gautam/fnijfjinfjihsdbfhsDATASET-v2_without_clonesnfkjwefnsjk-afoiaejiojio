//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define REPEAT 1000000

typedef struct Timer {
    struct timespec start;
    struct timespec end;
} Timer;

void begin(Timer *t) {
    clock_gettime(CLOCK_MONOTONIC, &t->start);
}

void end(Timer *t) {
    clock_gettime(CLOCK_MONOTONIC, &t->end);
}

double duration(Timer *t) {
    return (double)(t->end.tv_sec - t->start.tv_sec) + (double)(t->end.tv_nsec - t->start.tv_nsec) / 1e9;
}

void benchmark(const char *name, void (*func)(void)) {
    printf("%-20s: ", name);

    int64_t sum = 0;
    Timer t;
    begin(&t);
    for (int i = 0; i < REPEAT; i++) {
        func();
        sum += i;
    }
    end(&t);

    double tms = duration(&t);
    printf("%f s, %f ns/op\n", tms, tms / REPEAT * 1e9);
}

void func1() {
    int i = 0;
    while (i < 100000) i++;
}

void func2() {
    int i = 0;
    for (int j = 0; j < 100000; j++) i += j;
}

void func3() {
    char str[] = "Hello, world!";
    for (int i = 0; i < 100000; i++) str[i % strlen(str)]++;
}

int main() {
    benchmark("func1", func1);
    benchmark("func2", func2);
    benchmark("func3", func3);
    return 0;
}