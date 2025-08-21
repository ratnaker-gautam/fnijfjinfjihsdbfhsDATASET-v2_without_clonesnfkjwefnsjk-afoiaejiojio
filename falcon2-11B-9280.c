//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: enthusiastic
#include<stdio.h>
#include<stdlib.h>

struct Patient {
    char name[50];
    int age;
    char address[100];
    char phone_number[20];
};

struct Medicine {
    char name[50];
    char description[100];
    int price;
};

struct Record {
    int id;
    struct Patient patient;
    struct Medicine medicine;
    int date;
    int quantity;
    int price;
};

void main() {
    struct Record record;

    // Initialize the record structure
    record.id = 0;
    strcpy(record.patient.name, "John Doe");
    record.patient.age = 25;
    strcpy(record.patient.address, "123 Main St, New York, NY 10001");
    strcpy(record.patient.phone_number, "555-1234");
    strcpy(record.medicine.name, "Panadol");
    strcpy(record.medicine.description, "Pain Reliever");
    record.price = 10;
    record.date = 2022;
    record.quantity = 5;

    printf("Record ID: %d\n", record.id);
    printf("Name: %s\n", record.patient.name);
    printf("Age: %d\n", record.patient.age);
    printf("Address: %s\n", record.patient.address);
    printf("Phone Number: %s\n", record.patient.phone_number);
    printf("Medicine Name: %s\n", record.medicine.name);
    printf("Medicine Description: %s\n", record.medicine.description);
    printf("Price: $%.2f\n", record.price);
    printf("Date: %d/%d/%d\n", record.date / 100, record.date / 10 % 10, record.date % 10);
    printf("Quantity: %d\n", record.quantity);
    printf("Total Price: $%.2f\n", record.price * record.quantity);
}