//Gemma-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int baggage_id, baggage_weight, baggage_type;
    char baggage_owner_name[20];
    time_t baggage_arrival_time;

    printf("Please enter your name: ");
    scanf("%s", baggage_owner_name);

    printf("Please enter the weight of your baggage (in kilograms): ");
    scanf("%d", &baggage_weight);

    printf("Please select the type of your baggage: \n1. Hand luggage \n2. Checked baggage \n");
    scanf("%d", &baggage_type);

    baggage_id = generate_baggage_id();
    baggage_arrival_time = time(NULL);

    write_baggage_data(baggage_id, baggage_owner_name, baggage_weight, baggage_type, baggage_arrival_time);

    print_baggage_summary(baggage_id);

    return 0;
}

int generate_baggage_id()
{
    return rand() % 1000;
}

void write_baggage_data(int baggage_id, char *baggage_owner_name, int baggage_weight, int baggage_type, time_t baggage_arrival_time)
{
    FILE *fp = fopen("baggage_data.txt", "a");

    fprintf(fp, "Baggage ID: %d\n", baggage_id);
    fprintf(fp, "Owner Name: %s\n", baggage_owner_name);
    fprintf(fp, "Weight: %d\n", baggage_weight);
    fprintf(fp, "Type: %d\n", baggage_type);
    fprintf(fp, "Arrival Time: %ld\n", baggage_arrival_time);
    fprintf(fp, "\n");

    fclose(fp);
}

void print_baggage_summary(int baggage_id)
{
    FILE *fp = fopen("baggage_data.txt", "r");

    char line[1024];

    while (fgets(line, 1024, fp) != NULL)
    {
        if (line[0] == 'B' && line[1] == 'aggage' && line[2] == 'ID')
        {
            int id = atoi(line + 4);

            if (id == baggage_id)
            {
                printf("Baggage ID: %d\n", id);
                printf("Owner Name: %s\n", line + 11);
                printf("Weight: %d\n", atoi(line + 16));
                printf("Type: %d\n", atoi(line + 21));
                printf("Arrival Time: %ld\n", atoi(line + 26));
                printf("\n");
            }
        }
    }

    fclose(fp);
}