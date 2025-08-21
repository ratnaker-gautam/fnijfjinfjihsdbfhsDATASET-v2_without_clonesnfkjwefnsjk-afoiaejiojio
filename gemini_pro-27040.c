//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: accurate
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
    char gender;
    char address[100];
    char phone[20];
} person;

typedef struct {
    char name[50];
    char type[50];
    int quantity;
    float price;
} product;

typedef struct {
    char name[50];
    char date[20];
    char type[50];
    float amount;
} transaction;

typedef struct {
    char name[50];
    int age;
    char gender;
    char address[100];
    char phone[20];
    char occupation[50];
    float salary;
} employee;

typedef struct {
    char name[50];
    char type[50];
    int capacity;
    char location[100];
} warehouse;

typedef struct {
    char name[50];
    char type[50];
    int quantity;
    float price;
    char warehouse[50];
} inventory;

typedef struct {
    char name[50];
    char type[50];
    char description[200];
    float price;
} service;

int main() {
    // Create a database of persons
    person persons[] = {
        {"John Doe", 25, 'M', "123 Main Street", "555-1212"},
        {"Jane Doe", 22, 'F', "456 Elm Street", "555-1213"},
        {"Jack Smith", 30, 'M', "789 Oak Street", "555-1214"},
        {"Jill Smith", 28, 'F', "1011 Pine Street", "555-1215"},
        {"Michael Jones", 35, 'M', "1213 Maple Street", "555-1216"}
    };

    // Create a database of products
    product products[] = {
        {"Apple", "Fruit", 100, 1.00},
        {"Banana", "Fruit", 150, 1.50},
        {"Orange", "Fruit", 200, 2.00},
        {"Bread", "Food", 50, 2.50},
        {"Milk", "Food", 100, 3.00}
    };

    // Create a database of transactions
    transaction transactions[] = {
        {"John Doe", "2020-01-01", "Purchase", 100.00},
        {"Jane Doe", "2020-01-02", "Purchase", 150.00},
        {"Jack Smith", "2020-01-03", "Purchase", 200.00},
        {"Jill Smith", "2020-01-04", "Purchase", 250.00},
        {"Michael Jones", "2020-01-05", "Purchase", 300.00}
    };

    // Create a database of employees
    employee employees[] = {
        {"John Doe", 25, 'M', "123 Main Street", "555-1212", "Engineer", 50000.00},
        {"Jane Doe", 22, 'F', "456 Elm Street", "555-1213", "Accountant", 40000.00},
        {"Jack Smith", 30, 'M', "789 Oak Street", "555-1214", "Manager", 60000.00},
        {"Jill Smith", 28, 'F', "1011 Pine Street", "555-1215", "Secretary", 30000.00},
        {"Michael Jones", 35, 'M', "1213 Maple Street", "555-1216", "Salesman", 45000.00}
    };

    // Create a database of warehouses
    warehouse warehouses[] = {
        {"Warehouse A", "Central", 1000, "123 Main Street"},
        {"Warehouse B", "East", 500, "456 Elm Street"},
        {"Warehouse C", "West", 750, "789 Oak Street"}
    };

    // Create a database of inventory
    inventory inventory[] = {
        {"Apple", "Fruit", 100, 1.00, "Warehouse A"},
        {"Banana", "Fruit", 150, 1.50, "Warehouse B"},
        {"Orange", "Fruit", 200, 2.00, "Warehouse C"},
        {"Bread", "Food", 50, 2.50, "Warehouse A"},
        {"Milk", "Food", 100, 3.00, "Warehouse B"}
    };

    // Create a database of services
    service services[] = {
        {"Car Wash", "Automotive", "Wash your car", 10.00},
        {"Oil Change", "Automotive", "Change your oil", 20.00},
        {"Tire Rotation", "Automotive", "Rotate your tires", 30.00},
        {"Computer Repair", "Electronics", "Repair your computer", 50.00},
        {"Phone Repair", "Electronics", "Repair your phone", 40.00}
    };

    // Print the person database
    printf("Persons:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s %d %c %s %s\n", persons[i].name, persons[i].age, persons[i].gender, persons[i].address, persons[i].phone);
    }

    // Print the product database
    printf("\nProducts:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s %s %d %f\n", products[i].name, products[i].type, products[i].quantity, products[i].price);
    }

    // Print the transaction database
    printf("\nTransactions:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s %s %s %f\n", transactions[i].name, transactions[i].date, transactions[i].type, transactions[i].amount);
    }

    // Print the employee database
    printf("\nEmployees:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s %d %c %s %s %s %f\n", employees[i].name, employees[i].age, employees[i].gender, employees[i].address, employees[i].phone, employees[i].occupation, employees[i].salary);
    }

    // Print the warehouse database
    printf("\nWarehouses:\n");
    for (int i = 0; i < 3; i++) {
        printf("%s %s %d %s\n", warehouses[i].name, warehouses[i].type, warehouses[i].capacity, warehouses[i].location);
    }

    // Print the inventory database
    printf("\nInventory:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s %s %d %f %s\n", inventory[i].name, inventory[i].type, inventory[i].quantity, inventory[i].price, inventory[i].warehouse);
    }

    // Print the service database
    printf("\nServices:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s %s %s %f\n", services[i].name, services[i].type, services[i].description, services[i].price);
    }

    return 0;
}