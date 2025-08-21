//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LUCKY_NUMBERS 10
#define MAX_FORTUNE_LENGTH 100

typedef struct {
    int lucky_number;
    char fortune[MAX_FORTUNE_LENGTH];
} LuckyFortune;

void generate_lucky_number(int *lucky_number) {
    *lucky_number = rand() % 100;
}

void generate_fortune(char *fortune, int lucky_number) {
    switch (lucky_number) {
        case 1:
            strcpy(fortune, "You will meet someone special today.");
            break;
        case 2:
            strcpy(fortune, "A financial opportunity is coming your way.");
            break;
        case 3:
            strcpy(fortune, "Good health and happiness await you.");
            break;
        case 4:
            strcpy(fortune, "Beware of a jealous friend or coworker.");
            break;
        case 5:
            strcpy(fortune, "Travel is in your future, embrace new experiences.");
            break;
        case 6:
            strcpy(fortune, "An unexpected gift will bring you joy.");
            break;
        case 7:
            strcpy(fortune, "Success is within reach, stay focused and determined.");
            break;
        case 8:
            strcpy(fortune, "Be cautious with your finances, avoid unnecessary spending.");
            break;
        case 9:
            strcpy(fortune, "A new relationship or friendship is blossoming.");
            break;
        case 10:
            strcpy(fortune, "Your hard work will pay off, keep pushing forward.");
            break;
        default:
            strcpy(fortune, "Unknown fortune.");
            break;
    }
}

int main() {
    srand(time(NULL));

    int lucky_numbers[MAX_LUCKY_NUMBERS];
    LuckyFortune fortunes[MAX_LUCKY_NUMBERS];

    int num_lucky_numbers = 0;

    while (num_lucky_numbers < MAX_LUCKY_NUMBERS) {
        int lucky_number;
        generate_lucky_number(&lucky_number);

        if (num_lucky_numbers >= MAX_LUCKY_NUMBERS) {
            printf("Too many lucky numbers, ignoring %d.\n", lucky_number);
        } else {
            lucky_numbers[num_lucky_numbers] = lucky_number;
            generate_fortune(fortunes[num_lucky_numbers].fortune, lucky_number);
            fortunes[num_lucky_numbers].lucky_number = lucky_number;
            num_lucky_numbers++;
        }
    }

    printf("Your lucky numbers are:\n");
    for (int i = 0; i < num_lucky_numbers; i++) {
        printf("%d: %s\n", lucky_numbers[i], fortunes[i].fortune);
    }

    return 0;
}