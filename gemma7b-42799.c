//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define a structure for a product
    struct product
    {
        char name[20];
        float price;
        int quantity;
    };

    // Create an array of products
    struct product products[] =
    {
        {"Coffee", 2.50, 10},
        {"Tea", 3.00, 8},
        {"Juice", 2.00, 12},
        {"Water", 1.50, 15}
    };

    // Define a function to calculate the total cost of an order
    float calculate_total_cost(struct product *products, int num_products)
    {
        float total_cost = 0.0;

        for (int i = 0; i < num_products; i++)
        {
            total_cost += products[i].price * products[i].quantity;
        }

        return total_cost;
    }

    // Define a function to print the bill
    void print_bill(struct product *products, int num_products, float total_cost)
    {
        printf("-----------------------------------------------------\n");
        printf("C Cafe Billing System\n");
        printf("-----------------------------------------------------\n");

        printf("Items:\n");

        for (int i = 0; i < num_products; i++)
        {
            printf("%s - %d units @ $%.2f = $%.2f\n", products[i].name, products[i].quantity, products[i].price, products[i].price * products[i].quantity);
        }

        printf("Total Cost: $%.2f\n", total_cost);

        printf("Thank you for your order. Please enjoy your coffee!\n");
        printf("-----------------------------------------------------\n");
    }

    // Get the customer's order
    struct product *order = malloc(sizeof(struct product));
    printf("Enter the name of the product you want: ");
    scanf("%s", order->name);

    // Get the quantity of the product
    printf("Enter the quantity of the product you want: ");
    scanf("%d", &order->quantity);

    // Calculate the total cost of the order
    float total_cost = calculate_total_cost(products, 4);

    // Print the bill
    print_bill(products, 4, total_cost);

    return 0;
}