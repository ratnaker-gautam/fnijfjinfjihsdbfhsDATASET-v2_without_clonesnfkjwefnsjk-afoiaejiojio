//Falcon2-11B DATASET v1.0 Category: Weather simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

double getTemp(int day) {
    double temp;
    switch(day) {
        case 1:
            temp = 50;
            break;
        case 2:
            temp = 60;
            break;
        case 3:
            temp = 55;
            break;
        case 4:
            temp = 65;
            break;
        case 5:
            temp = 70;
            break;
        case 6:
            temp = 75;
            break;
        case 7:
            temp = 80;
            break;
        case 8:
            temp = 85;
            break;
        case 9:
            temp = 90;
            break;
        case 10:
            temp = 95;
            break;
        case 11:
            temp = 100;
            break;
        default:
            temp = -1;
            break;
    }
    return temp;
}

int main() {
    int day = 3;
    double temp = getTemp(day);
    printf("The temperature on day %d is %.2f degrees Celsius.\n", day, temp);
    return 0;
}