//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: ultraprecise
#include <errno.h>
#include <float.h>
#include <inttypes.h>
#include <math.h>
#include <signal.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#ifdef __MACH__
#include <mach/clock.h>
#include <mach/mach.h>
#endif

#define BENCHMARK_MAX_ITERATIONS (1 << 20)
#define BENCHMARK_WARMUP_ITERATIONS (1 << 10)
#define BENCHMARK_MEASUREMENT_ITERATIONS (1 << 14)

typedef uint64_t precise_timestamp_t;

static inline precise_timestamp_t get_precise_timestamp(void) {
#ifdef __MACH__
  clock_serv_t cclock;
  mach_timespec_t mts;
  host_get_clock_service(mach_host_self(), SYSTEM_CLOCK, &cclock);
  clock_get_time(cclock, &mts);
  mach_port_deallocate(mach_task_self(), cclock);
  return (precise_timestamp_t)mts.tv_sec * 1000000000 + (precise_timestamp_t)mts.tv_nsec;
#else
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (precise_timestamp_t)ts.tv_sec * 1000000000 + (precise_timestamp_t)ts.tv_nsec;
#endif
}

static inline double get_elapsed_time(precise_timestamp_t start, precise_timestamp_t end) {
  return (double)(end - start) / 1000000000.0;
}

static volatile uint64_t sink;

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <benchmark name>\n", argv[0]);
    return EXIT_FAILURE;
  }

  const char *benchmark_name = argv[1];

  printf("Benchmarking %s...\n\n", benchmark_name);

  // Warmup
  for (uint64_t i = 0; i < BENCHMARK_WARMUP_ITERATIONS; i++) {
    // Do nothing
  }

  // Measurement
  precise_timestamp_t start = get_precise_timestamp();
  for (uint64_t i = 0; i < BENCHMARK_MEASUREMENT_ITERATIONS; i++) {
    // Do something
    sink = i;
  }
  precise_timestamp_t end = get_precise_timestamp();

  double elapsed_time = get_elapsed_time(start, end);

  printf("Elapsed time: %.9f seconds\n", elapsed_time);

  // Print the result in a nice format
  printf("%s: %.9f seconds per iteration\n", benchmark_name, elapsed_time / BENCHMARK_MEASUREMENT_ITERATIONS);

  return EXIT_SUCCESS;
}