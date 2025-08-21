//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PHONE_NUMBER_LENGTH 20

typedef struct PhoneNumber
{
    char *number;
    struct PhoneNumber *next;
} PhoneNumber;

PhoneNumber *phoneNumber_create(char *number)
{
    PhoneNumber *new_phone_number = malloc(sizeof(PhoneNumber));
    new_phone_number->number = strdup(number);
    new_phone_number->next = NULL;

    return new_phone_number;
}

void phoneNumber_add(PhoneNumber *head, char *number)
{
    PhoneNumber *new_phone_number = phoneNumber_create(number);

    if (head == NULL)
    {
        head = new_phone_number;
    }
    else
    {
        phoneNumber_traverse(head, new_phone_number);
    }

    return;
}

void phoneNumber_traverse(PhoneNumber *head, PhoneNumber *new_phone_number)
{
    PhoneNumber *current_phone_number = head;

    while (current_phone_number)
    {
        if (strcmp(current_phone_number->number, new_phone_number->number) == 0)
        {
            return;
        }

        current_phone_number = current_phone_number->next;
    }

    head->next = new_phone_number;

    return;
}

void phoneNumber_print(PhoneNumber *head)
{
    PhoneNumber *current_phone_number = head;

    while (current_phone_number)
    {
        printf("%s\n", current_phone_number->number);

        current_phone_number = current_phone_number->next;
    }

    return;
}

int main()
{
    PhoneNumber *head = NULL;

    phoneNumber_add(head, "123-456-7890");
    phoneNumber_add(head, "555-232-1212");
    phoneNumber_add(head, "333-444-5678");
    phoneNumber_add(head, "987-654-2123");

    phoneNumber_print(head);

    return 0;
}