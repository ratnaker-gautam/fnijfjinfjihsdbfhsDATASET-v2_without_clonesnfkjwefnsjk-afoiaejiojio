//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

typedef unsigned long long ull;

#define BITFLIP(x,n) (x ^ (1ULL<<(n)))

void print_binary(int num) {
    int i;
    for (i = 31; i >= 0; i--)
        printf("%d", (num >> i & 1));
    printf("\n");
}

void print_binary_ull(ull num) {
    int i;
    for (i = 63; i >= 0; i--)
        printf("%d", (num >> i & 1));
    printf("\n");
}

void test_bitflip(int num, int pos) {
    printf("Testing Bitflip for int: Before\n");
    print_binary(num);
    num = BITFLIP(num, pos);
    printf("Testing Bitflip for int: After\n");
    print_binary(num);
}

void test_bitflip_ull(ull num, int pos) {
    printf("Testing Bitflip for ull: Before\n");
    print_binary_ull(num);
    num = BITFLIP(num, pos);
    printf("Testing Bitflip for ull: After\n");
    print_binary_ull(num);
}

int main() {
    int i, j, k;
    int test_cases = 16;
    int *int_numbers = (int *) malloc(test_cases * sizeof(int));
    ull *ull_numbers = (ull *) malloc(test_cases * sizeof(ull));

    for (i = 0; i < test_cases; i++) {
        int_numbers[i] = rand() % INT_MAX;
        ull_numbers[i] = pow(2, (ull) pow(2, rand() % 6)) - 1;

        printf("\nTest Case: %d\n", i+1);
        printf("Integer Number: ");
        print_binary(int_numbers[i]);
        printf("Bit Position: ");
        scanf("%d", &j);
        test_bitflip(int_numbers[i], j);

        printf("Unsigned Long Long Number: ");
        print_binary_ull(ull_numbers[i]);
        printf("Bit Position: ");
        scanf("%d", &k);
        test_bitflip_ull(ull_numbers[i], k);
    }

    free(int_numbers);
    free(ull_numbers);

    return 0;
}