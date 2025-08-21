//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: random
//This is a program that demonstrates the use of bitwise operations in C

#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main() {
    int a = 0b101010, b = 0b110011, c = 0;
    int mask = 0b111111;
    int result = 0;
    int i, j;

    //Bitwise AND operation
    printf("Bitwise AND operation:\n");
    for(i = 0; i < 8; i++) {
        if((a & mask) == 0) {
            printf("0");
        }
        else {
            printf("1");
        }
        mask >>= 1;
    }
    printf("\n");

    //Bitwise OR operation
    printf("Bitwise OR operation:\n");
    for(i = 0; i < 8; i++) {
        if((a | b) & mask) {
            printf("1");
        }
        else {
            printf("0");
        }
        mask >>= 1;
    }
    printf("\n");

    //Bitwise XOR operation
    printf("Bitwise XOR operation:\n");
    for(i = 0; i < 8; i++) {
        if((a ^ b) & mask) {
            printf("1");
        }
        else {
            printf("0");
        }
        mask >>= 1;
    }
    printf("\n");

    //Bitwise NOT operation
    printf("Bitwise NOT operation:\n");
    for(i = 0; i < 8; i++) {
        if(~a & mask) {
            printf("1");
        }
        else {
            printf("0");
        }
        mask >>= 1;
    }
    printf("\n");

    //Bitwise Left Shift operation
    printf("Bitwise Left Shift operation:\n");
    for(i = 0; i < 8; i++) {
        printf("%d", (a << i) & mask);
        mask >>= 1;
    }
    printf("\n");

    //Bitwise Right Shift operation
    printf("Bitwise Right Shift operation:\n");
    for(i = 0; i < 8; i++) {
        printf("%d", (a >> i) & mask);
        mask >>= 1;
    }
    printf("\n");

    //Bitwise Complement operation
    printf("Bitwise Complement operation:\n");
    for(i = 0; i < 8; i++) {
        printf("%d", ~a & mask);
        mask >>= 1;
    }
    printf("\n");

    return 0;
}