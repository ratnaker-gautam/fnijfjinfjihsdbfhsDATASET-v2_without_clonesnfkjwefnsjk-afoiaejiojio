//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBERS_PER_PERSON 10
#define MAX_PEOPLE 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_phone_numbers;
    char phone_numbers[MAX_NUMBERS_PER_PERSON][20];
} Person;

int main() {
    FILE *file;
    Person people[MAX_PEOPLE];
    int num_people = 0;

    // Open the phone book file for reading
    file = fopen("phone_book.txt", "r");
    if (file == NULL) {
        printf("Error opening phone book file.\n");
        return 1;
    }

    // Read in the people from the file
    char line[100];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *name = strtok(line, ",");
        if (name == NULL) {
            continue;
        }
        strcpy(people[num_people].name, name);
        people[num_people].num_phone_numbers = 0;
        char *phone_number;
        while ((phone_number = strtok(NULL, ","))!= NULL) {
            if (people[num_people].num_phone_numbers >= MAX_NUMBERS_PER_PERSON) {
                printf("Error: Too many phone numbers for %s.\n", name);
                return 1;
            }
            strcpy(people[num_people].phone_numbers[people[num_people].num_phone_numbers], phone_number);
            people[num_people].num_phone_numbers++;
        }
        num_people++;
    }

    // Close the phone book file
    fclose(file);

    // Open the phone book file for writing
    file = fopen("phone_book.txt", "w");
    if (file == NULL) {
        printf("Error opening phone book file for writing.\n");
        return 1;
    }

    // Write the people to the file
    for (int i = 0; i < num_people; i++) {
        fprintf(file, "%s,", people[i].name);
        for (int j = 0; j < people[i].num_phone_numbers; j++) {
            fprintf(file, "%s,", people[i].phone_numbers[j]);
        }
        fprintf(file, "\n");
    }

    // Close the phone book file
    fclose(file);

    return 0;
}