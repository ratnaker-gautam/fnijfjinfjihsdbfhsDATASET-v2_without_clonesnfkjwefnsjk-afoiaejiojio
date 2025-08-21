//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: surprised
#include <stdbool.h>
#include <stdint.h>

// Guards against integer overflow
bool add_safe(int32_t *a, int32_t *b, int32_t *result) {
    int64_t temp = (int64_t)*a + (int64_t)*b;
    if (temp > INT32_MAX || temp < INT32_MIN) {
        return false;
    }

    *result = (int32_t)temp;
    return true;
}

// Guards against integer underflow
bool sub_safe(int32_t *a, int32_t *b, int32_t *result) {
    int64_t temp = (int64_t)*a - (int64_t)*b;
    if (temp > INT32_MAX || temp < INT32_MIN) {
        return false;
    }

    *result = (int32_t)temp;
    return true;
}

// Guards against integer overflow on multiplication
bool mul_safe(int32_t *a, int32_t *b, int32_t *result) {
    int64_t temp = (int64_t)*a * (int64_t)*b;
    if (temp > INT32_MAX || temp < INT32_MIN) {
        return false;
    }

    *result = (int32_t)temp;
    return true;
}

// Guards against integer division by zero
bool div_safe(int32_t *a, int32_t *b, int32_t *result) {
    if (*b == 0) {
        return false;
    }

    *result = *a / *b;
    return true;
}

int main() {
    int32_t a = 10;
    int32_t b = 5;
    int32_t result = 0;

    if (add_safe(&a, &b, &result)) {
        printf("Addition result: %d\n", result);
    } else {
        printf("Addition overflowed!\n");
    }

    if (sub_safe(&a, &b, &result)) {
        printf("Subtraction result: %d\n", result);
    } else {
        printf("Subtraction underflowed!\n");
    }

    if (mul_safe(&a, &b, &result)) {
        printf("Multiplication result: %d\n", result);
    } else {
        printf("Multiplication overflowed!\n");
    }

    if (div_safe(&a, &b, &result)) {
        printf("Division result: %d\n", result);
    } else {
        printf("Division by zero!\n");
    }

    return 0;
}