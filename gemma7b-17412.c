//Gemma-7B DATASET v1.0 Category: System administration ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int sys_admin_menu();
    int user_menu();
    int option_select();

    char sys_admin_option;

    system("clear");

    // Display main menu options for system administrator
    printf("**System Administrator Menu:**\n");
    printf("1. User Management\n");
    printf("2. Network Configuration\n");
    printf("3. Security Settings\n");
    printf("4. System Monitoring\n");
    printf("Enter your selection: ");

    // Get the user's selection
    sys_admin_option = option_select();

    // Based on the user's selection, execute the appropriate function
    switch (sys_admin_option)
    {
        case 1:
            user_menu();
            break;
        case 2:
            // Network configuration function
            break;
        case 3:
            // Security settings function
            break;
        case 4:
            // System monitoring function
            break;
        default:
            printf("Invalid selection.\n");
    }

    return 0;
}

int sys_admin_menu()
{
    return 1;
}

int user_menu()
{
    return 2;
}

int option_select()
{
    int option;

    scanf("%d", &option);

    return option;
}