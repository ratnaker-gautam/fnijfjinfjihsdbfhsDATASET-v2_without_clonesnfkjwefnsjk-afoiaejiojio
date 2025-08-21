//GPT-4o-mini DATASET v1.0 Category: Medical Store Management System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEDICINES 100
#define MAX_USERS 10
#define NAME_LENGTH 50
#define PASSWORD_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    float price;
    int quantity;
} Medicine;

typedef struct {
    char username[NAME_LENGTH];
    char password[PASSWORD_LENGTH];
    int isAdmin;
} User;

Medicine medicines[MAX_MEDICINES];
int medicineCount = 0;
User users[MAX_USERS];
int userCount = 0;

void addMedicine() {
    if (medicineCount >= MAX_MEDICINES) {
        printf("Inventory is full! Cannot add more medicines.\n");
        return;
    }
    Medicine newMedicine;
    printf("Enter medicine name: ");
    scanf("%s", newMedicine.name);
    printf("Enter medicine price: ");
    scanf("%f", &newMedicine.price);
    printf("Enter medicine quantity: ");
    scanf("%d", &newMedicine.quantity);
    medicines[medicineCount++] = newMedicine;
    printf("Medicine added successfully!\n");
}

void displayMedicines() {
    printf("\nAvailable Medicines:\n");
    for (int i = 0; i < medicineCount; i++) {
        printf("Name: %s, Price: %.2f, Quantity: %d\n", medicines[i].name, medicines[i].price, medicines[i].quantity);
    }
}

void sellMedicine() {
    char name[NAME_LENGTH];
    int quantity;

    printf("Enter medicine name to sell: ");
    scanf("%s", name);
    printf("Enter quantity to sell: ");
    scanf("%d", &quantity);

    for (int i = 0; i < medicineCount; i++) {
        if (strcmp(medicines[i].name, name) == 0) {
            if (medicines[i].quantity >= quantity) {
                medicines[i].quantity -= quantity;
                float totalPrice = medicines[i].price * quantity;
                printf("Sold %d of %s. Total price: %.2f\n", quantity, name, totalPrice);
            } else {
                printf("Not enough quantity in stock!\n");
            }
            return;
        }
    }
    printf("Medicine not found!\n");
}

void registerUser(char *username, char *password, int isAdmin) {
    if (userCount >= MAX_USERS) {
        printf("User limit reached! Cannot add more users.\n");
        return;
    }
    strcpy(users[userCount].username, username);
    strcpy(users[userCount].password, password);
    users[userCount].isAdmin = isAdmin;
    userCount++;
    printf("User registered successfully!\n");
}

int authenticateUser(char *username, char *password) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0) {
            return i; // Return user index
        }
    }
    return -1; // User not found
}

void userMenu(int userIndex) {
    int choice;
    while (1) {
        printf("\n1. Display Medicines\n");
        if (users[userIndex].isAdmin) {
            printf("2. Add Medicine\n");
        }
        printf("3. Sell Medicine\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayMedicines();
                break;
            case 2:
                if (users[userIndex].isAdmin) addMedicine();
                else printf("Access Denied! Admins only.\n");
                break;
            case 3:
                sellMedicine();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

int main() {
    int adminChoice;
    char username[NAME_LENGTH], password[PASSWORD_LENGTH];
    registerUser("admin", "adminpassword", 1); // Initial admin account

    while (1) {
        printf("\n1. Login\n2. Register\nSelect an option: ");
        scanf("%d", &adminChoice);
        
        if (adminChoice == 1) {
            printf("Username: ");
            scanf("%s", username);
            printf("Password: ");
            scanf("%s", password);
            int userIndex = authenticateUser(username, password);
            if (userIndex != -1) {
                userMenu(userIndex);
            } else {
                printf("Invalid username or password!\n");
            }
        } else if (adminChoice == 2) {
            printf("Create a new username: ");
            scanf("%s", username);
            printf("Create a new password: ");
            scanf("%s", password);
            int isAdmin = 0;
            printf("Is this user an admin? (1 for Yes, 0 for No): ");
            scanf("%d", &isAdmin);
            registerUser(username, password, isAdmin);
        } else {
            printf("Invalid option! Please try again.\n");
        }
    }
    return 0;
}