//Gemma-7B DATASET v1.0 Category: Log analysis ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char log_entry[200] = "User John Doe logged in at 12:00 PM on January 1st, 2023. User purchased 50 units of product ABC at a price of $10. Total cost of purchase: $500. Transaction completed successfully.";

    // Analyze the log entry
    char *p = log_entry;
    while (p)
    {
        // Identify user name
        char *user_name = strstr(p, "User ");
        if (user_name)
        {
            printf("User name: %s\n", user_name + 5);
        }

        // Identify time of login
        char *time_of_login = strstr(p, "at");
        if (time_of_login)
        {
            printf("Time of login: %s\n", time_of_login + 3);
        }

        // Identify product name
        char *product_name = strstr(p, "product");
        if (product_name)
        {
            printf("Product name: %s\n", product_name + 8);
        }

        // Identify number of units purchased
        char *units_purchased = strstr(p, "units of");
        if (units_purchased)
        {
            printf("Number of units purchased: %s\n", units_purchased + 9);
        }

        // Identify price per unit
        char *price_per_unit = strstr(p, "$");
        if (price_per_unit)
        {
            printf("Price per unit: $%s\n", price_per_unit + 1);
        }

        // Identify total cost of purchase
        char *total_cost = strstr(p, "Total cost");
        if (total_cost)
        {
            printf("Total cost of purchase: $%s\n", total_cost + 11);
        }

        // Identify transaction completion
        char *transaction_completed = strstr(p, "Transaction completed");
        if (transaction_completed)
        {
            printf("Transaction completed successfully.\n");
        }

        p = strchr(p, '.');
    }

    return 0;
}