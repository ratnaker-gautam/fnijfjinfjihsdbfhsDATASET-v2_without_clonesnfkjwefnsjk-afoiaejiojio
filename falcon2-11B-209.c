//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_NUMBERS 100
#define MAX_LINE_LENGTH 20

typedef struct {
    int number;
    int covered;
} number_t;

void generate_numbers(number_t* numbers, int length) {
    for (int i = 0; i < length; i++) {
        numbers[i].number = rand() % 100 + 1;
        numbers[i].covered = 0;
    }
}

void print_line(number_t* numbers, int index) {
    for (int i = 0; i < MAX_LINE_LENGTH; i++) {
        if (numbers[index].covered) {
            printf("X");
        } else {
            printf("%d", numbers[index].number);
        }
    }
    printf("\n");
}

void print_bingo(number_t* numbers, int line_count, int num_lines) {
    for (int i = 0; i < MAX_NUMBERS; i++) {
        for (int j = 0; j < MAX_LINE_LENGTH; j++) {
            if (numbers[i].covered) {
                printf("X");
            } else {
                printf("_");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    number_t numbers[MAX_NUMBERS];
    generate_numbers(numbers, MAX_NUMBERS);

    int line_count = 0;
    int num_lines = 0;
    int index = 0;

    while (line_count < MAX_NUMBERS) {
        print_line(numbers, index);

        int covered_numbers = 0;
        for (int i = 0; i < MAX_LINE_LENGTH; i++) {
            if (numbers[index].covered) {
                covered_numbers++;
            }
        }

        if (covered_numbers == MAX_LINE_LENGTH) {
            print_bingo(numbers, line_count, num_lines);
            line_count++;
        }

        index++;
        index %= MAX_LINE_LENGTH;
    }

    return 0;
}