//Code Llama-13B DATASET v1.0 Category: Educational ; Style: future-proof
// A future-proof C educational example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define a structure to hold a person's name and age
struct Person {
    char name[100];
    int age;
};

// Define a structure to hold a person's address and phone number
struct Address {
    char street[100];
    char city[100];
    char state[100];
    char zip[100];
    char phone[100];
};

// Define a function to print a person's information
void printPerson(struct Person person) {
    printf("Name: %s\n", person.name);
    printf("Age: %d\n", person.age);
}

// Define a function to print a person's address
void printAddress(struct Address address) {
    printf("Street: %s\n", address.street);
    printf("City: %s\n", address.city);
    printf("State: %s\n", address.state);
    printf("Zip: %s\n", address.zip);
    printf("Phone: %s\n", address.phone);
}

// Define a function to print a person's information and address
void printPersonAndAddress(struct Person person, struct Address address) {
    printPerson(person);
    printAddress(address);
}

int main() {
    // Create a person with name "John Doe" and age 30
    struct Person person1 = {"John Doe", 30};

    // Create an address with street "123 Main St", city "Anytown", state "CA", zip "12345", and phone "555-555-5555"
    struct Address address1 = {"123 Main St", "Anytown", "CA", "12345", "555-555-5555"};

    // Print the person's information and address
    printPersonAndAddress(person1, address1);

    return 0;
}