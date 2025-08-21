//LLAMA2-13B DATASET v1.0 Category: Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_INPUT 1024
#define MAX_LEN 1024

int main() {
    int len;
    char str[MAX_LEN];
    char *p;
    char ch;
    int i, j;
    long int num = 0;
    struct timeval start, end;

    // Generate a random string
    for (i = 0; i < MAX_INPUT; i++) {
        ch = 'a' + (rand() % 26);
        str[i] = ch;
    }

    // Find the longest palindrome in the string
    p = str;
    len = 0;
    while (*p != '\0') {
        if (p[0] == p[len]) {
            len++;
            if (len > MAX_LEN - 1) {
                break;
            }
        } else {
            len = 0;
        }
        p++;
    }

    // Print the longest palindrome
    printf("Longest palindrome: %s\n", p);

    // Measure the time taken to find the palindrome
    gettimeofday(&start, NULL);
    for (i = 0; i < 100000; i++) {
        p = str;
        len = 0;
        while (*p != '\0') {
            if (p[0] == p[len]) {
                len++;
                if (len > MAX_LEN - 1) {
                    break;
                }
            } else {
                len = 0;
            }
            p++;
        }
    }
    gettimeofday(&end, NULL);
    num = (end.tv_sec - start.tv_sec) * 1000 + (end.tv_usec - start.tv_usec) / 1000;
    printf("Time taken: %ld milliseconds\n", num);

    return 0;
}