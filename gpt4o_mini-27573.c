//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SERVICES 5

typedef struct {
    char name[30];
    int priority;
} Service;

void display_services(Service services[], int count) {
    printf("Available Services to Optimize Boot:\n");
    for (int i = 0; i < count; i++) {
        printf("Service: %s | Priority: %d\n", services[i].name, services[i].priority);
    }
    printf("\n");
}

void bubble_sort(Service services[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (services[j].priority > services[j + 1].priority) {
                Service temp = services[j];
                services[j] = services[j + 1];
                services[j + 1] = temp;
            }
        }
    }
}

void run_services(Service services[], int count) {
    printf("Starting services in optimized order:\n");
    for (int i = 0; i < count; i++) {
        printf("Starting %s...\n", services[i].name);
        // Simulate service starting delay
        sleep(1);
    }
    printf("All services started successfully! Ready to go!\n");
}

int main() {
    Service services[MAX_SERVICES] = {
        {"Network Service", 3},
        {"Graphics Service", 2},
        {"Audio Service", 4},
        {"File System Service", 1},
        {"Security Service", 5}
    };

    int count = 5;
    char choice;

    printf("Welcome to the Boot Optimizer!\n");
    printf("Let's optimize your system's boot process!\n\n");

    while (1) {
        display_services(services, count);
        
        printf("Would you like to optimize your services? (y/n): ");
        scanf(" %c", &choice);

        if (choice == 'y' || choice == 'Y') {
            printf("Sorting services based on user-defined priorities...\n");
            bubble_sort(services, count);

            printf("Optimized Boot Order:\n");
            display_services(services, count);
            run_services(services, count);
            
            printf("\nThank you for using the Boot Optimizer! Enjoy your speedy boot!\n");
            break;
        } else if (choice == 'n' || choice == 'N') {
            printf("Alright, your current boot order remains unchanged.\n");
            run_services(services, count);
            
            printf("\nThank you for using the Boot Optimizer! See you next time!\n");
            break;
        } else {
            printf("Invalid choice! Please enter 'y' or 'n'.\n");
        }
    }

    return 0;
}