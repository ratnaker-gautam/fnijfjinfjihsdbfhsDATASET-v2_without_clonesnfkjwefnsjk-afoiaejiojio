//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000
#define MAX_DIGITS 1000

int main() {
    int numbers[MAX_NUMBERS];
    int count = 0;
    int first_num = 0, second_num = 1, next_num = 0, temp;
    int i, j;
    char num_str[MAX_DIGITS];

    srand(time(NULL));

    printf("Fibonacci sequence visualizer\n");
    printf("-----------------------------\n");
    printf("Press ENTER to start...\n");
    getchar();

    for(i=0; i<MAX_NUMBERS; i++) {
        numbers[i] = -1;
    }

    numbers[0] = 0;
    numbers[1] = 1;

    while(count < MAX_NUMBERS) {
        next_num = numbers[count] + numbers[count-1];
        temp = numbers[count];
        numbers[count] = next_num;
        numbers[count-1] = temp;
        count++;
    }

    printf("\nFibonacci sequence:\n");

    for(i=0; i<MAX_NUMBERS; i++) {
        if(numbers[i] >= 0) {
            j = 0;
            temp = numbers[i];

            while(temp > 0) {
                num_str[j] = temp%10 + '0';
                temp /= 10;
                j++;
            }

            printf("%d: %s\n", i+1, &num_str[j-1]);
        }
    }

    return 0;
}