//Falcon2-11B DATASET v1.0 Category: Task Scheduler ; Style: Claude Shannon
#include <stdio.h>

int is_odd(int n) {
    return ((n & 1) == 1);
}

int is_power_of_two(int n) {
    return ((n & (n - 1)) == 0);
}

int count_bits(int n) {
    int count = 0;
    while (n > 0) {
        n &= (n - 1);
        count++;
    }
    return count;
}

int is_perfect_square(int n) {
    int x = sqrt(n);
    return x * x == n;
}

int largest_power_of_two(int n) {
    int i = 0;
    while (1 << i <= n) {
        if ((1 << i) == n) {
            return (1 << i);
        }
        i++;
    }
    return 0;
}

int is_power_of_two_or_perfect_square(int n) {
    if (is_power_of_two(n) || is_perfect_square(n)) {
        return 1;
    }
    return 0;
}

int is_power_of_two_or_largest_power_of_two(int n) {
    if (is_power_of_two(n) || largest_power_of_two(n) > 0) {
        return 1;
    }
    return 0;
}

int main() {
    int n = 64;
    
    if (is_odd(n)) {
        printf("The number %d is odd.\n", n);
    }
    
    if (is_power_of_two(n)) {
        printf("The number %d is a power of two.\n", n);
    }
    
    if (count_bits(n) == 7) {
        printf("The number %d has 7 bits set.\n", n);
    }
    
    if (is_perfect_square(n)) {
        printf("The number %d is a perfect square.\n", n);
    }
    
    if (largest_power_of_two(n) > 0) {
        printf("The largest power of two less than or equal to %d is %d.\n", n, largest_power_of_two(n));
    }
    
    if (is_power_of_two_or_perfect_square(n)) {
        printf("The number %d is a power of two or a perfect square.\n", n);
    }
    
    if (is_power_of_two_or_largest_power_of_two(n)) {
        printf("The number %d is a power of two or the largest power of two less than or equal to %d.\n", n, n);
    }
    
    return 0;
}