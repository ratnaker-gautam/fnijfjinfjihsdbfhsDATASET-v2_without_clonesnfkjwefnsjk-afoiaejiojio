//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_ITEMS 50
#define MAX_LINE_LENGTH 256

typedef struct {
    char itemName[MAX_LINE_LENGTH];
    int purchasedCount;
} Item;

typedef struct {
    char username[MAX_LINE_LENGTH];
    Item items[MAX_ITEMS];
    int itemCount;
} User;

void initializeUser(User *user, const char *username) {
    strcpy(user->username, username);
    user->itemCount = 0;
}

void addItem(User *user, const char *itemName) {
    for (int i = 0; i < user->itemCount; i++) {
        if (strcmp(user->items[i].itemName, itemName) == 0) {
            user->items[i].purchasedCount++;
            return;
        }
    }
    strcpy(user->items[user->itemCount].itemName, itemName);
    user->items[user->itemCount].purchasedCount = 1;
    user->itemCount++;
}

void displayUserInsights(const User *user) {
    printf("User: %s\n", user->username);
    printf("Purchased Items:\n");
    for (int i = 0; i < user->itemCount; i++) {
        printf(" - %s: %d times\n", user->items[i].itemName, user->items[i].purchasedCount);
    }
}

void analyzeShoppingData(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    User users[MAX_USERS];
    int userCount = 0;
    char line[MAX_LINE_LENGTH];
    
    while (fgets(line, sizeof(line), file)) {
        char *username = strtok(line, ",");
        char *itemName = strtok(NULL, ",");

        // Strip newline
        itemName[strcspn(itemName, "\n")] = 0;

        int userIndex = -1;
        for (int i = 0; i < userCount; i++) {
            if (strcmp(users[i].username, username) == 0) {
                userIndex = i;
                break;
            }
        }

        if (userIndex == -1) {
            initializeUser(&users[userCount], username);
            userIndex = userCount++;
        }
        
        addItem(&users[userIndex], itemName);
    }

    fclose(file);

    // Display insights for each user
    for (int i = 0; i < userCount; i++) {
        displayUserInsights(&users[i]);
    }
}

int main() {
    const char *filename = "shopping_data.txt";
    analyzeShoppingData(filename);
    return 0;
}