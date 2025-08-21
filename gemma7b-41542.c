//Gemma-7B DATASET v1.0 Category: System administration ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void sys_admin_menu()
{
    int choice;

    printf("\nWelcome to the System Administration Menu:");
    printf("\n1. User Management");
    printf("\n2. Network Management");
    printf("\n3. Security Management");
    printf("\n4. System Monitoring");
    printf("\nPlease select an option:");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            user_management();
            break;
        case 2:
            network_management();
            break;
        case 3:
            security_management();
            break;
        case 4:
            system_monitoring();
            break;
        default:
            printf("Invalid choice.");
    }
}

void user_management()
{
    // Manage user accounts, passwords, and permissions
}

void network_management()
{
    // Manage network devices, connections, and security
}

void security_management()
{
    // Manage system security, firewalls, and intrusion detection systems
}

void system_monitoring()
{
    // Monitor system performance, resource usage, and security events
}

int main()
{
    sys_admin_menu();

    return 0;
}