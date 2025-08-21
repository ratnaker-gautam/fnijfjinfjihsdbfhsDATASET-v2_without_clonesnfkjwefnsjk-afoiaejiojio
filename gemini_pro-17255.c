//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define CONFIG_ENABLED_FEATURE_A 1
#define CONFIG_ENABLED_FEATURE_B 0
#define CONFIG_ENABLED_FEATURE_C 1

#define CONFIG_DEBUG_LEVEL 3

#if CONFIG_DEBUG_LEVEL >= 2
#define DEBUG_PRINT(fmt, ...) fprintf(stderr, fmt, __VA_ARGS__)
#else
#define DEBUG_PRINT(fmt, ...)
#endif

#if CONFIG_ENABLED_FEATURE_A
static void feature_a(void)
{
    DEBUG_PRINT("%s\n", __func__);
}
#endif

#if CONFIG_ENABLED_FEATURE_B
static void feature_b(void)
{
    DEBUG_PRINT("%s\n", __func__);
}
#endif

#if CONFIG_ENABLED_FEATURE_C
static void feature_c(void)
{
    DEBUG_PRINT("%s\n", __func__);
}
#endif

static void example_function(void)
{
#if CONFIG_ENABLED_FEATURE_A
    feature_a();
#endif

#if CONFIG_ENABLED_FEATURE_B
    feature_b();
#endif

#if CONFIG_ENABLED_FEATURE_C
    feature_c();
#endif
}

int main(void)
{
    example_function();

    return EXIT_SUCCESS;
}