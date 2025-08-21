//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_SYSTEMS 10
#define SYSTEM_NAME_LENGTH 50
#define MEMORY_LENGTH 20

typedef struct System {
    char name[SYSTEM_NAME_LENGTH];
    int boot_time; // in milliseconds
    int memory_usage; // in MB
} System;

System systems[MAX_SYSTEMS];
int system_count = 0;

// Function to add a new system
void add_system(const char *name, int boot_time, int memory_usage) {
    if(system_count < MAX_SYSTEMS) {
        strncpy(systems[system_count].name, name, SYSTEM_NAME_LENGTH - 1);
        systems[system_count].name[SYSTEM_NAME_LENGTH - 1] = '\0';
        systems[system_count].boot_time = boot_time;
        systems[system_count].memory_usage = memory_usage;
        system_count++;
        printf("Added system: %s\n", name);
    } else {
        printf("Cannot add more systems. Maximum limit reached.\n");
    }
}

// Function to display all systems
void display_systems() {
    printf("\n=== Available Bootable Systems ===\n");
    for(int i = 0; i < system_count; i++) {
        printf("System Name: %s | Boot Time: %d ms | Memory Usage: %d MB\n",
                systems[i].name, systems[i].boot_time, systems[i].memory_usage);
    }
}

// Function to optimize boot time by choosing a system
void optimize_boot() {
    int min_boot_index = 0;
    for(int i = 1; i < system_count; i++) {
        if(systems[i].boot_time < systems[min_boot_index].boot_time) {
            min_boot_index = i;
        }
    }

    printf("\nOptimized Boot System Selected: %s\n", systems[min_boot_index].name);
    usleep(systems[min_boot_index].boot_time * 1000); // Simulate booting
    printf("%s Booted Successfully!\n", systems[min_boot_index].name);
}

// Function to simulate post-apocalyptic scavenging for resources
void scavenging() {
    printf("\nSearching for rare resources...\n");
    sleep(1); // Simulate time taken to find resources
    int additional_memory = rand() % 4 + 1; // Find between 1-4 MB
    int boot_time_reduction = rand() % 300 + 100; // Reduce boot time by 100-400 ms
    printf("Scavenged: +%d MB Memory, -%d ms Boot Time\n", additional_memory, boot_time_reduction);
    
    // Enhance the optimal system's performance
    systems[0].memory_usage += additional_memory;
    if ((systems[0].boot_time - boot_time_reduction) > 0) {
        systems[0].boot_time -= boot_time_reduction;
    }
}

// Main program flow
int main() {
    // Initialize seed for random generator
    srand(time(NULL));
    
    // Control flow for the boot optimization
    printf("=== Post-Apocalyptic Boot Optimization ===\n");
    
    add_system("Epoch-1", 1500, 512);
    add_system("Titanium-Guard", 2200, 256);
    add_system("Requiem-Flux", 900, 128);
    add_system("Omega-001", 1800, 1024);
    
    display_systems();
    
    char choice;
    while(1) {
        printf("\nWould you like to scavenge for resources? (y/n): ");
        scanf(" %c", &choice);
        
        if(choice == 'y') {
            scavenging();
            display_systems();
        } else if(choice == 'n') {
            break;
        } else {
            printf("Invalid option. Please enter 'y' or 'n'.\n");
        }
    }

    // Boot the optimized system
    optimize_boot();

    printf("\nThe world may be ravaged, but your booting skills shone brightly in the darkness.\n");
    return 0;
}