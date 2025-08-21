//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PERIOD_TABLE_SIZE 118

typedef struct PeriodicTableElement
{
    char name[20];
    int atomic_number;
    float atomic_mass;
    char block_number;
    char group_number;
    char physical_state;
    char electron_configuration[200];
} PeriodicTableElement;

PeriodicTableElement periodic_table[PERIOD_TABLE_SIZE];

void initialize_periodic_table()
{
    for (int i = 0; i < PERIOD_TABLE_SIZE; i++)
    {
        periodic_table[i].name[0] = '\0';
        periodic_table[i].atomic_number = 0;
        periodic_table[i].atomic_mass = 0.0f;
        periodic_table[i].block_number = '\0';
        periodic_table[i].group_number = '\0';
        periodic_table[i].physical_state = '\0';
        periodic_table[i].electron_configuration[0] = '\0';
    }
}

void print_periodic_table()
{
    for (int i = 0; i < PERIOD_TABLE_SIZE; i++)
    {
        if (periodic_table[i].name[0] != '\0')
        {
            printf("%-20s | ", periodic_table[i].name);
            printf("%4d | ", periodic_table[i].atomic_number);
            printf("%6.2f | ", periodic_table[i].atomic_mass);
            printf("%c | ", periodic_table[i].block_number);
            printf("%c | ", periodic_table[i].group_number);
            printf("%c | ", periodic_table[i].physical_state);
            printf("%s | ", periodic_table[i].electron_configuration);
            printf("\n");
        }
    }
}

int main()
{
    initialize_periodic_table();
    print_periodic_table();

    return 0;
}