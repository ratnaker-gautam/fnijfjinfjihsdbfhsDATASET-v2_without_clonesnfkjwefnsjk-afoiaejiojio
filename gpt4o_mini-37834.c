//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define ITEM_NAME_LENGTH 50

typedef struct {
    char name[ITEM_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} FileSystem;

void initializeFileSystem(FileSystem* fs) {
    fs->count = 0;
    printf("The remnants of civilization echo through the rusted machines...\n");
}

void addItem(FileSystem* fs, const char* name, int quantity) {
    if (fs->count >= MAX_ITEMS) {
        printf("The scavengers have hoarded too much! Capacity reached.\n");
        return;
    }
    strcpy(fs->items[fs->count].name, name);
    fs->items[fs->count].quantity = quantity;
    fs->count++;
    printf("You found %d of %s in the ruin of a once-bustling market!\n", quantity, name);
}

void deleteItem(FileSystem* fs, const char* name) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->items[i].name, name) == 0) {
            // Shift items to fill gap
            for (int j = i; j < fs->count - 1; j++) {
                fs->items[j] = fs->items[j + 1];
            }
            fs->count--;
            printf("You have sacrificed %s for survival... may it serve you in the next battle.\n", name);
            return;
        }
    }
    printf("The item %s is not found in the wasteland inventory.\n", name);
}

void listItems(const FileSystem* fs) {
    if (fs->count == 0) {
        printf("Your inventory is barren, the wasteland has left you with nothing...\n");
        return;
    }
    printf("You survey your belongings:\n");
    for (int i = 0; i < fs->count; i++) {
        printf("- %s (%d)\n", fs->items[i].name, fs->items[i].quantity);
    }
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);
    
    char command[100];
    char itemName[ITEM_NAME_LENGTH];
    int quantity;

    while (1) {
        printf("\nCommand (add <name> <quantity>, delete <name>, list, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "add", 3) == 0) {
            sscanf(command + 4, "%s %d", itemName, &quantity);
            addItem(&fs, itemName, quantity);
        } else if (strncmp(command, "delete", 6) == 0) {
            sscanf(command + 7, "%s", itemName);
            deleteItem(&fs, itemName);
        } else if (strcmp(command, "list") == 0) {
            listItems(&fs);
        } else if (strcmp(command, "exit") == 0) {
            printf("You leave the survival program... hoping to find more supplies.\n");
            break;
        } else {
            printf("Unknown command. The wasteland waits...\n");
        }
    }

    return 0;
}