//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: funny
#include <stdio.h>
#include <string.h>

#define MAX_CUSTOMERS 10
#define MAX_ORDERS 5

// Structure to hold customer details
struct Customer {
    char name[50];
    char order[MAX_ORDERS][50];
    int orderCount;
};

// Function prototypes
void takeOrder(struct Customer *customer);
void printReceipt(struct Customer customer);
void displayMenu();
void hilariousResponse(char *order);

int main() {
    struct Customer customers[MAX_CUSTOMERS];
    int customerCount = 0;
    char choice;

    printf("Welcome to the Crazy Coffee Shop!\n");
    
    while (customerCount < MAX_CUSTOMERS) {
        printf("\nCustomer %d, please enter your name: ", customerCount + 1);
        fgets(customers[customerCount].name, sizeof(customers[customerCount].name), stdin);
        strtok(customers[customerCount].name, "\n"); // Remove newline character
        
        takeOrder(&customers[customerCount]);
        printReceipt(customers[customerCount]);
        customerCount++;

        printf("\nDo you want to take another order? (Y/N): ");
        scanf(" %c", &choice);
        getchar(); // Consume newline after scanf

        if (choice == 'N' || choice == 'n') {
            break;
        }
    }

    printf("\nThanks for visiting the Crazy Coffee Shop! See you next time!\n");
    return 0;
}

void takeOrder(struct Customer *customer) {
    printf("Hello %s! Here’s our ridiculous menu:\n", customer->name);
    displayMenu();

    customer->orderCount = 0;
    while (customer->orderCount < MAX_ORDERS) {
        printf("Please enter your order (or type 'done' to finish): ");
        fgets(customer->order[customer->orderCount], sizeof(customer->order[customer->orderCount]), stdin);
        strtok(customer->order[customer->orderCount], "\n"); // Remove newline character

        if (strcmp(customer->order[customer->orderCount], "done") == 0) {
            break;
        }

        hilariousResponse(customer->order[customer->orderCount]);
        customer->orderCount++;
    }
}

void printReceipt(struct Customer customer) {
    printf("\n--- Receipt for %s ---\n", customer.name);
    for (int i = 0; i < customer.orderCount; i++) {
        printf("%d. %s\n", i + 1, customer.order[i]);
    }
    printf("--------------------------\n");
}

void displayMenu() {
    printf("1. Espresso - 'Effervescence in a cup'\n");
    printf("2. Latte - 'Because who doesn’t like milk in their coffee?'\n");
    printf("3. Mocha - 'The chocolate hug you desperately need'\n");
    printf("4. Sourdough Cappuccino - 'Yeah, it sounds confusing but it's great!'\n");
    printf("5. Unicorn Frappe - 'I swear it’s real!'\n");
}

void hilariousResponse(char *order) {
    printf("You just ordered a %s! That's a %s choice!\n", order, 
           (strstr(order, "Unicorn") != NULL) ? "magical" : 
           (strstr(order, "Sourdough") != NULL) ? "bready" : 
           (strstr(order, "Espresso") != NULL) ? "quick" : "totally legitimate");
}