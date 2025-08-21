//GPT-4o-mini DATASET v1.0 Category: Product Inventory System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 10
#define MAX_PRODUCTS 50
#define NAME_LENGTH 30
#define DESC_LENGTH 100

typedef struct {
    int id;
    char name[NAME_LENGTH];
    char description[DESC_LENGTH];
    int quantity;
    float price;
} Product;

typedef struct {
    char username[NAME_LENGTH];
    Product products[MAX_PRODUCTS];
    int productCount;
} User;

User users[MAX_USERS];
int userCount = 0;

void addUser(const char *username) {
    if (userCount < MAX_USERS) {
        strncpy(users[userCount].username, username, NAME_LENGTH);
        users[userCount].productCount = 0;
        userCount++;
        printf("User %s added successfully!\n", username);
    } else {
        printf("User limit reached!\n");
    }
}

int findUser(const char *username) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            return i;
        }
    }
    return -1; // Not found
}

void addProduct(int userIndex, const char *name, const char *description, int quantity, float price) {
    if (users[userIndex].productCount < MAX_PRODUCTS) {
        Product *p = &users[userIndex].products[users[userIndex].productCount];
        p->id = users[userIndex].productCount + 1; // Simple ID assigning
        strncpy(p->name, name, NAME_LENGTH);
        strncpy(p->description, description, DESC_LENGTH);
        p->quantity = quantity;
        p->price = price;
        users[userIndex].productCount++;
        printf("Product %s added successfully for user %s!\n", name, users[userIndex].username);
    } else {
        printf("Maximum products reached for user %s!\n", users[userIndex].username);
    }
}

void displayProducts(int userIndex) {
    printf("Products for user %s:\n", users[userIndex].username);
    for (int i = 0; i < users[userIndex].productCount; i++) {
        Product *p = &users[userIndex].products[i];
        printf("ID: %d, Name: %s, Description: %s, Quantity: %d, Price: %.2f\n",
               p->id, p->name, p->description, p->quantity, p->price);
    }
}

void removeProduct(int userIndex, int productID) {
    for (int i = 0; i < users[userIndex].productCount; i++) {
        if (users[userIndex].products[i].id == productID) {
            // Shift products down
            for (int j = i; j < users[userIndex].productCount - 1; j++) {
                users[userIndex].products[j] = users[userIndex].products[j + 1];
            }
            users[userIndex].productCount--;
            printf("Product ID %d removed successfully!\n", productID);
            return;
        }
    }
    printf("Product ID %d not found!\n", productID);
}

void displayUsers() {
    printf("Registered users:\n");
    for (int i = 0; i < userCount; i++) {
        printf("%s\n", users[i].username);
    }
}

int main() {
    char command[100];
    printf("Welcome to the Product Inventory System\n");

    while (1) {
        printf("Enter a command (adduser, addproduct, display, remove, users, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove newline

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strncmp(command, "adduser ", 8) == 0) {
            addUser(command + 8);
        } else if (strncmp(command, "addproduct ", 11) == 0) {
            char name[NAME_LENGTH], desc[DESC_LENGTH];
            int userID, quantity;
            float price;
            sscanf(command + 11, "%d %s %s %d %f", &userID, name, desc, &quantity, &price);
            addProduct(userID - 1, name, desc, quantity, price);
        } else if (strcmp(command, "display") == 0) {
            int userID;
            printf("Enter user ID to display products: ");
            scanf("%d", &userID);
            getchar(); // Consume newline
            if (userID > 0 && userID <= userCount) {
                displayProducts(userID - 1);
            } else {
                printf("Invalid user ID!\n");
            }
        } else if (strncmp(command, "remove ", 7) == 0) {
            int userID, productID;
            sscanf(command + 7, "%d %d", &userID, &productID);
            removeProduct(userID - 1, productID);
        } else if (strcmp(command, "users") == 0) {
            displayUsers();
        } else {
            printf("Unknown command!\n");
        }
    }

    return 0;
}