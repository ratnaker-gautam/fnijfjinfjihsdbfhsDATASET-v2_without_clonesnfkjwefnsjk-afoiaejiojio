//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MAX_DIGITS 10

int main() {
    int numbers[MAX_NUMBERS];
    int num_of_numbers;
    int i, j, k, temp;
    int digit_sum;
    int total_sum = 0;
    int avg_sum = 0;
    int mode_sum = 0;
    int mode_count = 0;
    int mode_num;

    srand(time(NULL));

    // generate random numbers
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100;
    }

    // get number of numbers from user
    printf("Enter the number of numbers: ");
    scanf("%d", &num_of_numbers);

    // check if number of numbers is valid
    if (num_of_numbers <= 0 || num_of_numbers > MAX_NUMBERS) {
        printf("Invalid number of numbers.\n");
        return 1;
    }

    // sort numbers in ascending order
    for (i = 0; i < num_of_numbers - 1; i++) {
        for (j = i + 1; j < num_of_numbers; j++) {
            if (numbers[i] > numbers[j]) {
                temp = numbers[i];
                numbers[i] = numbers[j];
                numbers[j] = temp;
            }
        }
    }

    // calculate digit sum
    for (i = 0; i < num_of_numbers; i++) {
        digit_sum = 0;
        temp = numbers[i];
        while (temp!= 0) {
            digit_sum += temp % 10;
            temp /= 10;
        }
        total_sum += digit_sum;
    }

    // calculate average digit sum
    avg_sum = total_sum / num_of_numbers;

    // calculate mode digit sum
    mode_count = 0;
    for (i = 0; i < num_of_numbers; i++) {
        if (numbers[i] == mode_num) {
            mode_count++;
        } else if (mode_count == 0) {
            mode_num = numbers[i];
            mode_count = 1;
        } else if (mode_count > 0) {
            mode_count--;
        }
    }
    mode_sum = mode_num;

    // print results
    printf("Number of numbers: %d\n", num_of_numbers);
    printf("Total digit sum: %d\n", total_sum);
    printf("Average digit sum: %d\n", avg_sum);
    printf("Mode digit sum: %d\n", mode_sum);

    return 0;
}