//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <math.h>

int main() {
    char str[100];
    int i, j, k, l;
    double sum, product, power;

    printf("Enter a string: ");
    fgets(str, 100, stdin);

    // Tokenize the string into individual characters
    for (i = 0; str[i] != '\0'; i++) {
        printf("Token %d: %c\n", i, str[i]);
    }

    // Calculate the sum of the characters
    sum = 0;
    for (i = 0; str[i] != '\0'; i++) {
        sum += (double)str[i];
    }
    printf("Sum of characters: %f\n", sum);

    // Calculate the product of the characters
    product = 1;
    for (i = 0; str[i] != '\0'; i++) {
        product *= (double)str[i];
    }
    printf("Product of characters: %f\n", product);

    // Calculate the power of the string
    power = 1;
    for (i = 0; str[i] != '\0'; i++) {
        power *= (double)str[i];
    }
    printf("Power of string: %f\n", power);

    // Calculate the average of the characters
    double average = 0;
    for (i = 0; str[i] != '\0'; i++) {
        average += (double)str[i];
    }
    average /= (double)strlen(str);
    printf("Average of characters: %f\n", average);

    // Calculate the standard deviation of the characters
    double variance = 0;
    for (i = 0; str[i] != '\0'; i++) {
        variance += (double)(str[i] - average)*(str[i] - average);
    }
    variance /= (double)strlen(str);
    variance = sqrt(variance);
    printf("Standard deviation of characters: %f\n", variance);

    return 0;
}