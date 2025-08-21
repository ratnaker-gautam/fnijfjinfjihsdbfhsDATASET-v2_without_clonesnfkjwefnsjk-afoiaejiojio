//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: thoughtful
#include "stdio.h"
#include "stdlib.h"

void main()
{
    int choice;
    printf("Enter 1 for series circuit, 2 for parallel circuit, or 3 for series-parallel circuit: ");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            seriesCircuit();
            break;
        case 2:
            parallelCircuit();
            break;
        case 3:
            seriesParallelCircuit();
            break;
        default:
            printf("Invalid input.\n");
    }

    return;
}

void seriesCircuit()
{
    int r1, r2, r3, v, i;

    printf("Enter the resistance of the first resistor (in ohms): ");
    scanf("%d", &r1);

    printf("Enter the resistance of the second resistor (in ohms): ");
    scanf("%d", &r2);

    printf("Enter the resistance of the third resistor (in ohms): ");
    scanf("%d", &r3);

    printf("Enter the voltage (in volts): ");
    scanf("%d", &v);

    i = v / (r1 + r2 + r3);

    printf("The current flowing through the circuit (in amps) is: %.2f\n", i);
}

void parallelCircuit()
{
    int r1, r2, r3, v, i1, i2, i3;

    printf("Enter the resistance of the first resistor (in ohms): ");
    scanf("%d", &r1);

    printf("Enter the resistance of the second resistor (in ohms): ");
    scanf("%d", &r2);

    printf("Enter the resistance of the third resistor (in ohms): ");
    scanf("%d", &r3);

    printf("Enter the voltage (in volts): ");
    scanf("%d", &v);

    i1 = v / (r1 * (r2 * r3) / (r1 * r2 * r3));
    i2 = v / (r2 * (r1 * r3) / (r1 * r2 * r3));
    i3 = v / (r3 * (r1 * r2) / (r1 * r2 * r3));

    printf("The current flowing through the first resistor (in amps) is: %.2f\n", i1);
    printf("The current flowing through the second resistor (in amps) is: %.2f\n", i2);
    printf("The current flowing through the third resistor (in amps) is: %.2f\n", i3);
}

void seriesParallelCircuit()
{
    int r1, r2, r3, v, iTotal, i1, i2, i3;

    printf("Enter the resistance of the first resistor (in ohms): ");
    scanf("%d", &r1);

    printf("Enter the resistance of the second resistor (in ohms): ");
    scanf("%d", &r2);

    printf("Enter the resistance of the third resistor (in ohms): ");
    scanf("%d", &r3);

    printf("Enter the voltage (in volts): ");
    scanf("%d", &v);

    iTotal = v / (r1 + r2 + r3);
    i1 = iTotal * r1 / (r1 + r2 + r3);
    i2 = iTotal * r2 / (r1 + r2 + r3);
    i3 = iTotal * r3 / (r1 + r2 + r3);

    printf("The total current flowing through the circuit (in amps) is: %.2f\n", iTotal);
    printf("The current flowing through the first resistor (in amps) is: %.2f\n", i1);
    printf("The current flowing through the second resistor (in amps) is: %.2f\n", i2);
    printf("The current flowing through the third resistor (in amps) is: %.2f\n", i3);
}