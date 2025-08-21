//Gemma-7B DATASET v1.0 Category: Expense Tracker ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{

    // Create a surrealist expense tracker database
    struct expense_node *head = NULL;
    struct expense_node *tail = NULL;

    // Define the expense node structure
    struct expense_node
    {
        char name[20];
        int amount;
        struct expense_node *next;
    };

    // Insert an expense into the database
    void insert_expense(char *name, int amount)
    {
        // Allocate a new expense node
        struct expense_node *new_node = (struct expense_node *)malloc(sizeof(struct expense_node));

        // Copy the expense name and amount into the new node
        strcpy(new_node->name, name);
        new_node->amount = amount;

        // If the database is empty, make the new node the head and tail
        if (head == NULL)
        {
            head = new_node;
            tail = new_node;
        }
        // Otherwise, add the new node to the tail
        else
        {
            tail->next = new_node;
            tail = new_node;
        }
    }

    // Print the expenses in the database
    void print_expenses(void)
    {
        struct expense_node *current = head;

        // Iterate over the expenses and print them
        while (current)
        {
            printf("%s: %d\n", current->name, current->amount);
            current = current->next;
        }
    }

    // Insert some expenses into the database
    insert_expense("Coffee", 5);
    insert_expense("Pizza", 10);
    insert_expense("Groceries", 20);

    // Print the expenses in the database
    print_expenses();

    return 0;
}