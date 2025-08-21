//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    int age;
    char address[100];
} Person;

int main() {
    // Initialize data
    Person data[5] = {
        {1, "John", 25, "123 Main St"},
        {2, "Jane", 30, "456 Elm St"},
        {3, "Bob", 40, "789 Oak St"},
        {4, "Alice", 35, "101 Maple St"},
        {5, "Charlie", 28, "555 Pine St"}
    };
    
    // Corrupt data
    data[2].name[0] = '\0';
    data[3].age = 0;
    data[4].address[10] = '\0';
    
    // Recover data
    int numRecovered = 0;
    for (int i = 0; i < 5; i++) {
        if (data[i].name[0] == '\0') {
            printf("Recovering person %d's name...\n", i+1);
            strcpy(data[i].name, "Unknown");
        }
        if (data[i].age == 0) {
            printf("Recovering person %d's age...\n", i+1);
            data[i].age = 25;
        }
        if (data[i].address[10] == '\0') {
            printf("Recovering person %d's address...\n", i+1);
            strcpy(data[i].address, "Unknown");
        }
        if (data[i].name[0]!= '\0' && data[i].age!= 0 && data[i].address[10]!= '\0') {
            numRecovered++;
        }
    }
    
    printf("Data recovery complete! %d records recovered.\n", numRecovered);
    
    return 0;
}