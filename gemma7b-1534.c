//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_PHONE_NUMBERS 10

typedef struct PhoneNumber
{
    char name[50];
    int phone_number[10];
} PhoneNumber;

PhoneNumber phone_book[MAX_PHONE_NUMBERS];

void add_phone_number(char* name, int phone_number)
{
    int i = 0;
    for (; i < MAX_PHONE_NUMBERS && phone_book[i].name[0] != '\0'; i++)
    {
        ;
    }

    phone_book[i].name[0] = '\0';
    strcpy(phone_book[i].name, name);
    phone_book[i].phone_number[0] = phone_number;
    phone_book[i].phone_number[1] = phone_book[i].phone_number[2] = phone_book[i].phone_number[3] = phone_book[i].phone_number[4] = phone_book[i].phone_number[5] = phone_book[i].phone_number[6] = phone_book[i].phone_number[7] = phone_book[i].phone_number[8] = phone_book[i].phone_number[9] = -1;
}

void search_phone_number(char* name)
{
    int i = 0;
    for (; phone_book[i].name[0] != '\0'; i++)
    {
        if (strcmp(phone_book[i].name, name) == 0)
        {
            printf("Phone number: ");
            for (int j = 0; phone_book[i].phone_number[j] != -1; j++)
            {
                printf("%d ", phone_book[i].phone_number[j]);
            }
            printf("\n");
            return;
        }
    }

    printf("Name not found.\n");
}

int main()
{
    add_phone_number("John Doe", 123456);
    add_phone_number("Jane Doe", 543214);
    add_phone_number("Bob Smith", 654321);

    search_phone_number("John Doe");
    search_phone_number("Jane Doe");
    search_phone_number("Bob Smith");

    return 0;
}