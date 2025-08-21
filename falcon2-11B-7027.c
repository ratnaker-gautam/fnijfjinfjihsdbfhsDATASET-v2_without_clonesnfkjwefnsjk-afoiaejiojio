//Falcon2-11B DATASET v1.0 Category: Data structures visualization ; Style: protected
#include <stdio.h>

// Define a structure to hold the data
struct data {
    char name[20];
    int age;
    float height;
};

// Define an array to hold the data
struct data dataArray[5];

// Print out the data in the array
void printDataArray(void) {
    int i;

    // Loop through the array and print out each element
    for (i = 0; i < 5; i++) {
        // Print out the name
        printf("%s\n", dataArray[i].name);

        // Print out the age
        printf("Age: %d\n", dataArray[i].age);

        // Print out the height
        printf("Height: %f\n", dataArray[i].height);
    }
}

int main(void) {
    // Initialize the dataArray
    dataArray[0].name[0] = 'A';
    dataArray[0].name[1] = 'n';
    dataArray[0].name[2] = 'n';
    dataArray[0].name[3] = 'a';
    dataArray[0].name[4] = '\0';
    dataArray[0].age = 10;
    dataArray[0].height = 1.5f;

    dataArray[1].name[0] = 'B';
    dataArray[1].name[1] = 'e';
    dataArray[1].name[2] = 'n';
    dataArray[1].name[3] = 'n';
    dataArray[1].name[4] = '\0';
    dataArray[1].age = 20;
    dataArray[1].height = 1.8f;

    dataArray[2].name[0] = 'C';
    dataArray[2].name[1] = 'a';
    dataArray[2].name[2] = 'r';
    dataArray[2].name[3] = 'l';
    dataArray[2].name[4] = '\0';
    dataArray[2].age = 30;
    dataArray[2].height = 1.9f;

    dataArray[3].name[0] = 'D';
    dataArray[3].name[1] = 'e';
    dataArray[3].name[2] = 'n';
    dataArray[3].name[3] = 'n';
    dataArray[3].name[4] = '\0';
    dataArray[3].age = 40;
    dataArray[3].height = 1.6f;

    dataArray[4].name[0] = 'E';
    dataArray[4].name[1] = 'l';
    dataArray[4].name[2] = 'i';
    dataArray[4].name[3] = 'z';
    dataArray[4].name[4] = '\0';
    dataArray[4].age = 50;
    dataArray[4].height = 1.2f;

    // Print out the data in the array
    printDataArray();

    return 0;
}