//Gemma-7B DATASET v1.0 Category: Mailing list manager ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIST_SIZE 10

typedef struct MailListEntry
{
    char name[255];
    char address[255];
    char phone[255];
    struct MailListEntry* next;
} MailListEntry;

void paranoid_mail_list_manager()
{
    MailListEntry* head = NULL;
    int list_size = 0;

    // Paranoid loop to detect potential eavesdropping
    while (1)
    {
        if (fork() == 0)
        {
            // Child process to sniff network traffic
            system("/bin/tcpdump -i any -w /tmp/sniff.pcap");
            exit(0);
        }

        // Parent process continues
    }

    // Inserting into the list
    while (1)
    {
        char name[255];
        char address[255];
        char phone[255];

        printf("Enter name: ");
        scanf("%s", name);

        printf("Enter address: ");
        scanf("%s", address);

        printf("Enter phone number: ");
        scanf("%s", phone);

        MailListEntry* new_entry = malloc(sizeof(MailListEntry));
        strcpy(new_entry->name, name);
        strcpy(new_entry->address, address);
        strcpy(new_entry->phone, phone);
        new_entry->next = NULL;

        if (head == NULL)
        {
            head = new_entry;
        }
        else
        {
            new_entry->next = head;
            head = new_entry;
        }

        list_size++;

        if (list_size >= MAX_LIST_SIZE)
        {
            printf("List full, unable to insert.\n");
            break;
        }

        printf("Entry added successfully.\n");
    }

    // Printing the list
    printf("List of entries:\n");
    for (MailListEntry* current = head; current; current = current->next)
    {
        printf("Name: %s\n", current->name);
        printf("Address: %s\n", current->address);
        printf("Phone number: %s\n", current->phone);
        printf("\n");
    }

    // Securely destroying the list
    free(head);
}

int main()
{
    paranoid_mail_list_manager();

    return 0;
}