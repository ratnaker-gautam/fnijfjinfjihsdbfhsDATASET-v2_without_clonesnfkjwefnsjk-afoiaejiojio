//Falcon2-11B DATASET v1.0 Category: Metadata Extractor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LENGTH 100
#define BUF_SIZE 100

typedef struct {
    char* name;
    int age;
    char* city;
    bool isStudent;
} Person;

int main() {
    Person p1, p2, p3;
    char* buf1[MAX_LENGTH], buf2[MAX_LENGTH];

    // Creating three people
    p1.name = "John Doe";
    p1.age = 25;
    p1.city = "New York";
    p1.isStudent = false;

    p2.name = "Jane Doe";
    p2.age = 30;
    p2.city = "San Francisco";
    p2.isStudent = true;

    p3.name = "Bob Smith";
    p3.age = 40;
    p3.city = "Los Angeles";
    p3.isStudent = false;

    // Creating buffers for name and city
    int i;
    for (i = 0; i < MAX_LENGTH; i++) {
        buf1[i] = (char*)malloc(sizeof(char) * BUF_SIZE);
        buf2[i] = (char*)malloc(sizeof(char) * BUF_SIZE);
    }

    // Displaying name and city of p1
    strcpy(buf1[0], p1.name);
    strcpy(buf2[0], p1.city);
    printf("Name: %s, City: %s\n", buf1[0], buf2[0]);

    // Displaying name and city of p2
    strcpy(buf1[1], p2.name);
    strcpy(buf2[1], p2.city);
    printf("Name: %s, City: %s\n", buf1[1], buf2[1]);

    // Displaying name and city of p3
    strcpy(buf1[2], p3.name);
    strcpy(buf2[2], p3.city);
    printf("Name: %s, City: %s\n", buf1[2], buf2[2]);

    // Freeing memory
    for (i = 0; i < MAX_LENGTH; i++) {
        free(buf1[i]);
        free(buf2[i]);
    }

    return 0;
}