//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

typedef struct {
    char name[50];
    char address[100];
    int phone;
    int quantity;
    char description[100];
} Item;

void readItems(Item items[]) {
    FILE *fp;
    char ch;
    int i = 0;

    fp = fopen("items.txt", "r");

    if (fp == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (ch == '\n') {
            items[i].name[strcspn(items[i].name, "\r")] = '\0';
            items[i].address[strcspn(items[i].address, "\r")] = '\0';
            items[i].description[strcspn(items[i].description, "\r")] = '\0';
            i++;
        } else {
            if (ch == ',') {
                items[i].quantity = atoi(items[i].description);
                items[i].description[strcspn(items[i].description, ",")] = '\0';
            } else if (ch == '"') {
                strcat(items[i].description, &ch);
            } else {
                strcat(items[i].description, &ch);
            }
        }
    }

    fclose(fp);
}

void displayItems(Item items[]) {
    int i;

    for (i = 0; i < MAX_SIZE; i++) {
        if (items[i].name[0]!= '\0') {
            printf("Name: %s\n", items[i].name);
            printf("Address: %s\n", items[i].address);
            printf("Phone: %d\n", items[i].phone);
            printf("Quantity: %d\n", items[i].quantity);
            printf("Description: %s\n\n", items[i].description);
        }
    }
}

void searchItem(Item items[], char search[]) {
    int i;

    for (i = 0; i < MAX_SIZE; i++) {
        if (strcmp(items[i].name, search) == 0) {
            printf("Item found:\n");
            printf("Name: %s\n", items[i].name);
            printf("Address: %s\n", items[i].address);
            printf("Phone: %d\n", items[i].phone);
            printf("Quantity: %d\n", items[i].quantity);
            printf("Description: %s\n", items[i].description);
        }
    }
}

int main() {
    Item items[MAX_SIZE];

    readItems(items);
    displayItems(items);

    char search[50];
    printf("Enter item name to search: ");
    scanf("%s", search);

    searchItem(items, search);

    return 0;
}