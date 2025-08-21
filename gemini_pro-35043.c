//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <signal.h>
#include <assert.h>

#define MAX_SAMPLES 1000

static volatile int running = 1;

static void
sighandler(int signum)
{
    running = 0;
}

int
main(void)
{
    struct rusage start, end;
    struct timeval elapsed;
    double cpu_secs;
    int i;

    // Register signal handler for SIGINT
    signal(SIGINT, sighandler);

    // Start timing
    getrusage(RUSAGE_SELF, &start);

    // Do some work that consumes CPU
    for (i = 0; running && i < MAX_SAMPLES; i++) {
        long double x = 0.0;
        long double y = 1.0;
        long double z;
        long double a = 1e-12;
        long double b = 1e-14;
        int j;

        for (j = 0; j < 100000; j++) {
            x = sin(x) * cos(y) * tan(z);
            y = log10(x) - log10(z) * sqrt(y) * tan(z);
            z = pow(exp(x), sin(y) + cos(z)) - tan(y) * sqrt(z);
        }

        if (x + y + z < a + b || x + y + z > a - b) {
            printf("Error: x + y + z != a + b\n");
            exit(1);
        }
    }

    // Stop timing
    getrusage(RUSAGE_SELF, &end);

    // Calculate elapsed time
    timersub(&end.ru_utime, &start.ru_utime, &elapsed);
    cpu_secs = elapsed.tv_sec + elapsed.tv_usec / 1000000.0;

    // Print CPU usage
    printf("CPU usage: %.2f seconds\n", cpu_secs);

    return 0;
}