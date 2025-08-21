//Gemma-7B DATASET v1.0 Category: System administration ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void sys_admin_menu()
{
    int choice;
    printf("\nWelcome to the System Administration Menu:\n");
    printf("1. View System Inventory\n");
    printf("2. Add New System User\n");
    printf("3. Modify Existing User\n");
    printf("4. Delete User\n");
    printf("Please enter your choice:");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            view_system_inventory();
            break;
        case 2:
            add_new_system_user();
            break;
        case 3:
            modify_existing_user();
            break;
        case 4:
            delete_user();
            break;
        default:
            printf("Invalid choice. Please try again.\n");
    }
}

void view_system_inventory()
{
    printf("System Inventory:\n");
    printf("---------------------\n");
    printf("Hardware:\n");
    printf("  - Servers\n");
    printf("  - Desktops\n");
    printf("  - Laptops\n");
    printf("Software:\n");
    printf("  - Operating Systems\n");
    printf("  - Applications\n");
    printf("  - Databases\n");
    printf("---------------------\n");
}

void add_new_system_user()
{
    printf("Add New System User:\n");
    printf("---------------------\n");
    printf("Enter user name:");
    char username[20];
    scanf("%s", username);
    printf("Enter user password:");
    char userpass[20];
    scanf("%s", userpass);
    printf("Enter user role:");
    char userrole[20];
    scanf("%s", userrole);
    printf("---------------------\n");
}

void modify_existing_user()
{
    printf("Modify Existing User:\n");
    printf("---------------------\n");
    printf("Enter user name:");
    char username[20];
    scanf("%s", username);
    printf("Enter new user password:");
    char newpass[20];
    scanf("%s", newpass);
    printf("Enter new user role:");
    char newrole[20];
    scanf("%s", newrole);
    printf("---------------------\n");
}

void delete_user()
{
    printf("Delete User:\n");
    printf("---------------------\n");
    printf("Enter user name:");
    char username[20];
    scanf("%s", username);
    printf("Are you sure you want to delete this user? (Y/N):");
    char confirm;
    scanf("%c", &confirm);
    if (confirm == 'Y')
    {
        printf("User deleted.\n");
    }
    else
    {
        printf("User deletion cancelled.\n");
    }
    printf("---------------------\n");
}

int main()
{
    sys_admin_menu();

    return 0;
}