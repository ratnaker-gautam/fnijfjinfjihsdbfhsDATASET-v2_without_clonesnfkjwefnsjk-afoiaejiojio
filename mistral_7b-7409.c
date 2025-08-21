//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int i, j, k, sum, num;
    double pi, area;
    char name[50];

    srand(time(NULL));

    pi = 3.14159265358979323846;

    printf("Enter number of sides for polygon: ");
    scanf("%d", &num);

    printf("Enter side length: ");
    scanf("%d", &sum);

    if (num < 3) {
        printf("Error: number of sides must be greater than or equal to 3.\n");
        return 1;
    }

    area = sum * (pi * pow(sum, num - 2.0) / (2 * (num - 2.0)));

    printf("Area of polygon with %d sides and side length %d is %.2lf square units.\n", num, sum, area);

    printf("Enter your name: ");
    scanf("%s", name);

    printf("Hello %s, your age will be calculated based on current time.\n", name);

    time_t now;
    struct tm *local;

    now = time(NULL);
    local = localtime(&now);

    printf("Your current age is %d years.\n", local->tm_year + 1900 - 1980);

    printf("Enter the number of times you want to print your name:\n");
    scanf("%d", &k);

    for (i = 0; i < k; i++) {
        printf("%s\n", name);
    }

    printf("Enter the first number: ");
    scanf("%d", &i);

    printf("Enter the second number: ");
    scanf("%d", &j);

    for (k = i; k <= j; k++) {
        if (k % 2 == 0) {
            printf("%d is even\n", k);
        } else {
            printf("%d is odd\n", k);
        }
    }

    return 0;
}