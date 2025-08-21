//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void display_cpu_info();
void display_memory_info();
void display_disk_info();
void display_logged_in_users();
void clear_screen();

// Main function
int main() {
    char choice[2];
    do {
        clear_screen();
        printf("=====================================\n");
        printf("      Simple System Admin Tool      \n");
        printf("=====================================\n");
        printf("1. Show CPU Information\n");
        printf("2. Show Memory Usage\n");
        printf("3. Show Disk Usage\n");
        printf("4. Show Logged-in Users\n");
        printf("5. Exit\n");
        printf("=====================================\n");
        printf("Choose an option (1-5): ");
        fgets(choice, sizeof(choice), stdin);
        
        switch (choice[0]) {
            case '1':
                display_cpu_info();
                break;
            case '2':
                display_memory_info();
                break;
            case '3':
                display_disk_info();
                break;
            case '4':
                display_logged_in_users();
                break;
            case '5':
                printf("Exiting the system admin tool. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please choose between 1 to 5.\n");
        }
        printf("Press Enter to continue...");
        getchar();
    } while (1);
    
    return 0;
}

// Function to display CPU information
void display_cpu_info() {
    printf("Fetching CPU Information...\n");
    system("lscpu | grep 'Model name'");
    system("lscpu | grep 'CPU MHz'");
    printf("=====================================\n");
}

// Function to display Memory usage
void display_memory_info() {
    printf("Fetching Memory Usage...\n");
    system("free -h");
    printf("=====================================\n");
}

// Function to display Disk usage
void display_disk_info() {
    printf("Fetching Disk Usage...\n");
    system("df -h");
    printf("=====================================\n");
}

// Function to display logged-in users
void display_logged_in_users() {
    printf("Fetching Logged-in Users...\n");
    system("who");
    printf("=====================================\n");
}

// Function to clear the screen
void clear_screen() {
    #ifdef __linux__
        system("clear");
    #else
        system("cls");
    #endif
}