//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <math.h>
#include <time.h>

#define MAX_NUM 1000000
#define MAX_PRIMES 100
#define MAX_ITERATIONS 1000

int is_prime(int num) {
    int i;
    for (i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int num, count = 0;
    int primes[MAX_PRIMES] = {2};
    srand(time(0));
    printf("In fair Verona, where we lay our scene,\n");
    printf("Two households, both alike in dignity,\n");
    printf("In civil brawls, which, from ancient grudge break to new mutiny,\n");
    printf("Where civil blood makes civil hands unclean.\n\n");
    printf("From forth the fatal loins of these two foes\n");
    printf("A pair of star-cross'd lovers take their life;\n");
    printf("Whose misadventured piteous overthrows\n");
    printf("Do with their death bury their parents' strife.\n\n");
    printf("The fearful passage of their death-mark'd love,\n");
    printf("And the continuance of their parents' rage,\n");
    printf("Which, but their children's end, nought could remove,\n");
    printf("Is now the two hours' traffic of our stage;\n");
    printf("The which if you with patient ears attend,\n");
    printf("What here shall miss, our toil shall strive to mend.\n\n");
    while (count < MAX_PRIMES) {
        num = rand() % MAX_NUM;
        if (is_prime(num)) {
            primes[count++] = num;
        }
    }
    printf("The noble Montagues and Capulets,\n");
    printf("Both alike in dignity and prime numbers,\n");
    printf("In fair Verona, where we lay our scene.\n");
    printf("From ancient grudge break to new mutiny,\n");
    printf("Where civil blood makes civil hands unclean.\n\n");
    printf("From forth the fatal loins of these two foes\n");
    printf("A pair of star-cross'd prime numbers take their life;\n");
    printf("Whose misadventured piteous overthrows\n");
    printf("Do with their death bury their parents' strife.\n\n");
    printf("The fearful passage of their death-mark'd love,\n");
    printf("And the continuance of their parents' rage,\n");
    printf("Which, but their children's end, nought could remove,\n");
    printf("Is now the two hours' traffic of our stage;\n");
    printf("The which if you with patient ears attend,\n");
    printf("What here shall miss, our toil shall strive to mend.\n\n");
    return 0;
}