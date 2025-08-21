//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_TESTS 5
#define BUFFER_SIZE 1024

typedef struct {
    char *host;
    char *url;
    char *file;
} test_t;

test_t tests[NUM_TESTS] = {
    {"speedtest.net", "/speedtest/", ""},
    {"fast.com", "/", ""},
    {"speedof.me", "/", ""},
    {"testmy.net", "/", ""},
    {"pingtest.net", "/", ""}
};

double run_test(test_t *test, int *success) {
    char buffer[BUFFER_SIZE];
    FILE *fp = fopen(test->url, "r");
    if (!fp) {
        *success = 0;
        return 0;
    }

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    size_t bytes_read = 0;
    while (fgets(buffer, BUFFER_SIZE, fp)!= NULL) {
        bytes_read += strlen(buffer);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double duration = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    double speed = bytes_read / duration;
    *success = 1;
    return speed;
}

int main() {
    int i, j;
    double speeds[NUM_TESTS];

    printf("Internet Speed Test\n");
    printf("Host\tSpeed (Mbps)\n");

    for (i = 0; i < NUM_TESTS; i++) {
        int success = 0;
        double speed = run_test(&tests[i], &success);

        if (success) {
            printf("%s\t%.2f\n", tests[i].host, speed);
        } else {
            printf("%s\tTest Failed\n", tests[i].host);
        }
    }

    return 0;
}