//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: future-proof
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_ITEMS 50
#define MAX_NAME 20

//Structure for a menu item
typedef struct{
    char name[MAX_NAME];
    float price;
}MenuItem;

//Structure for a customer order
typedef struct{
    int numItems;
    MenuItem items[MAX_ITEMS];
}CustomerOrder;

//Function to add a menu item
void addMenuItem(MenuItem menuItems[], int numItems, char name[], float price){
    strcpy(menuItems[numItems].name, name);
    menuItems[numItems].price = price;
    numItems++;
}

//Function to remove a menu item
void removeMenuItem(MenuItem menuItems[], int numItems, int index){
    for(int i=index; i<numItems-1; i++){
        strcpy(menuItems[i].name, menuItems[i+1].name);
        menuItems[i].price = menuItems[i+1].price;
    }
    numItems--;
}

//Function to display the menu
void displayMenu(MenuItem menuItems[], int numItems){
    printf("Menu:\n");
    for(int i=0; i<numItems; i++){
        printf("%s - $%.2f\n", menuItems[i].name, menuItems[i].price);
    }
}

//Function to place an order
void placeOrder(CustomerOrder order){
    printf("Order:\n");
    for(int i=0; i<order.numItems; i++){
        printf("%s - $%.2f\n", order.items[i].name, order.items[i].price);
    }
    printf("Total: $%.2f\n", order.items[0].price*order.numItems);
}

//Main function
int main(){
    MenuItem menuItems[MAX_ITEMS];
    int numMenuItems = 0;

    //Add some menu items
    addMenuItem(menuItems, numMenuItems, "Coffee", 3.50);
    addMenuItem(menuItems, numMenuItems, "Tea", 2.50);
    addMenuItem(menuItems, numMenuItems, "Sandwich", 5.00);

    //Display the menu
    displayMenu(menuItems, numMenuItems);

    //Take an order
    CustomerOrder order;
    order.numItems = 1;
    strcpy(order.items[0].name, "Coffee");

    //Display the order
    placeOrder(order);

    return 0;
}