//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef enum {
    LOGIC_0,
    LOGIC_1
} logic_value;

typedef struct {
    logic_value value;
    size_t count;
} recursive_logic_value;

recursive_logic_value logic_and(recursive_logic_value l1, recursive_logic_value l2) {
    recursive_logic_value result;

    if (l1.value == LOGIC_0 || l2.value == LOGIC_0) {
        result.value = LOGIC_0;
        result.count = l1.count + l2.count;
    } else {
        result.value = LOGIC_1;
        result.count = l1.count + l2.count + 1;
    }

    return result;
}

recursive_logic_value logic_or(recursive_logic_value l1, recursive_logic_value l2) {
    recursive_logic_value result;

    if (l1.value == LOGIC_1 || l2.value == LOGIC_1) {
        result.value = LOGIC_1;
        result.count = l1.count + l2.count;
    } else {
        result.value = LOGIC_0;
        result.count = l1.count + l2.count + 1;
    }

    return result;
}

recursive_logic_value logic_not(recursive_logic_value l) {
    recursive_logic_value result;

    if (l.value == LOGIC_0) {
        result.value = LOGIC_1;
        result.count = l.count + 1;
    } else {
        result.value = LOGIC_0;
        result.count = l.count + 1;
    }

    return result;
}

int main() {
    recursive_logic_value l1 = {LOGIC_1, 0};
    recursive_logic_value l2 = {LOGIC_0, 0};
    recursive_logic_value result;

    result = logic_and(l1, l2);
    printf("RESULT: %d %d\n", result.value, result.count);

    result = logic_or(l1, l2);
    printf("RESULT: %d %d\n", result.value, result.count);

    result = logic_not(l1);
    printf("RESULT: %d %d\n", result.value, result.count);

    return 0;
}