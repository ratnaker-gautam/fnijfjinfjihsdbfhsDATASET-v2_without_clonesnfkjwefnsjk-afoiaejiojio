//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    char date_of_birth[20];
    int age;
    float height;
    float weight;
} Customer;

typedef struct {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    char date_of_birth[20];
    int age;
    float height;
    float weight;
    float total_spent;
} CustomerRecord;

typedef struct {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    char date_of_birth[20];
    int age;
    float height;
    float weight;
    float total_spent;
    float credit_limit;
} VIP;

int main() {
    // Creating a customer record
    CustomerRecord customer = {
       .name = "John Doe",
       .address = "123 Main St",
       .phone = "555-1234",
       .email = "johndoe@example.com",
       .date_of_birth = "01/01/1980",
       .age = 41,
       .height = 1.75,
       .weight = 70.5,
       .total_spent = 1000.0
    };

    // Creating a VIP customer record
    VIP vip = {
       .name = "Jane Smith",
       .address = "456 Oak St",
       .phone = "555-5678",
       .email = "janesmith@example.com",
       .date_of_birth = "02/02/1985",
       .age = 36,
       .height = 1.65,
       .weight = 55.0,
       .total_spent = 1500.0,
       .credit_limit = 2000.0
    };

    // Outputting the customer records
    printf("Customer Record:\n");
    printf("Name: %s\n", customer.name);
    printf("Address: %s\n", customer.address);
    printf("Phone: %s\n", customer.phone);
    printf("Email: %s\n", customer.email);
    printf("Date of Birth: %s\n", customer.date_of_birth);
    printf("Age: %d\n", customer.age);
    printf("Height: %.2f m\n", customer.height);
    printf("Weight: %.2f kg\n", customer.weight);
    printf("Total Spent: $%.2f\n", customer.total_spent);

    printf("\nVIP Customer Record:\n");
    printf("Name: %s\n", vip.name);
    printf("Address: %s\n", vip.address);
    printf("Phone: %s\n", vip.phone);
    printf("Email: %s\n", vip.email);
    printf("Date of Birth: %s\n", vip.date_of_birth);
    printf("Age: %d\n", vip.age);
    printf("Height: %.2f m\n", vip.height);
    printf("Weight: %.2f kg\n", vip.weight);
    printf("Total Spent: $%.2f\n", vip.total_spent);
    printf("Credit Limit: $%.2f\n", vip.credit_limit);

    return 0;
}