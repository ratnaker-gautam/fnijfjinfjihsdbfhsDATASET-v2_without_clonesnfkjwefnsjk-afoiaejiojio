//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 25
#define MIN_NUM 5

// In medieval times, numbers were represented using Roman numerals
// Let's create a function to convert decimal numbers to Roman numerals
void decToRoman(int num) {
    int nums[13] = {0, 1000, 5000, 10000, 50000, 100000, 500000, 1000000, 5000000, 10000000, 50000000, 100000000, 500000000};
    char *roman = (char*)calloc(21, sizeof(char));
    int i = 0, divisor = 1;

    for(; num > 0; num -= divisor) {
        i++;
        divisor = nums[i];
        int numDigits = num / divisor;

        for(int j = 0; j < numDigits; j++) {
            if(num % divisor == 0) {
                switch(i) {
                    case 0: strcat(roman, "I"); break;
                    case 1: strcat(roman, "V"); break;
                    case 2: strcat(roman, "X"); break;
                    case 3: strcat(roman, "L"); break;
                    case 4: strcat(roman, "C"); break;
                    case 5: strcat(roman, "D"); break;
                    case 6: strcat(roman, "M"); break;
                }
            } else {
                switch(i) {
                    case 1: strcat(roman, "IV"); break;
                    case 2: strcat(roman, "IX"); break;
                    case 3: strcat(roman, "XL"); break;
                    case 4: strcat(roman, "XC"); break;
                    case 5: strcat(roman, "CD"); break;
                    case 6: strcat(roman, "CM"); break;
                }
                num -= divisor;
            }
            divisor /= 10;
        }
    }

    printf("%d = %s\n", num, roman);
    free(roman);
}

// A medieval knight would often carry a shield with a unique number
// Let's create a function to generate a unique shield number
int generateShieldNumber() {
    int num = rand() % (MAX_NUM - MIN_NUM + 1) + MIN_NUM;
    return num;
}

// The knight would proudly display his shield number for all to see
int main() {
    srand(time(NULL));
    int shieldNumber = generateShieldNumber();
    printf("Knight %s, your shield number is:\n", getenv("USER"));
    decToRoman(shieldNumber);
    return 0;
}