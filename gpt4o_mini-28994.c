//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_FACILITIES 5
#define MAX_ENERGY 5000

typedef struct {
    char name[50];
    double energyConsumption; // in kilowatts
    double availableEnergy;   // in kilowatts
    double resourceAllocation; // percentage of total energy
} Facility;

void initializeFacilities(Facility *facilities);
void calculateEnergyNeeds(Facility *facilities);
void simulateResourceAllocation(Facility *facilities);
void displayFacilities(Facility *facilities);

int main() {
    Facility facilities[NUM_FACILITIES];
    
    printf("=== Space Colony Energy Management System ===\n");

    initializeFacilities(facilities);
    calculateEnergyNeeds(facilities);
    simulateResourceAllocation(facilities);
    displayFacilities(facilities);

    return 0;
}

void initializeFacilities(Facility *facilities) {
    const char *names[NUM_FACILITIES] = {
        "Life Support Hub",
        "Research Lab",
        "Hydroponics Unit",
        "Energy Reactor",
        "Cybernetic Workshop"
    };

    for (int i = 0; i < NUM_FACILITIES; i++) {
        strcpy(facilities[i].name, names[i]);
        facilities[i].energyConsumption = (rand() % 1000 + 500); // Random energy consumption from 500W to 1500W
        facilities[i].availableEnergy = MAX_ENERGY; // Initially all facilities have the max energy available
        facilities[i].resourceAllocation = 0.0; // No allocation initially
    }
}

void calculateEnergyNeeds(Facility *facilities) {
    printf("\nCalculating energy needs for each facility...\n");
    for (int i = 0; i < NUM_FACILITIES; i++) {
        printf("Facility: %s\n", facilities[i].name);
        printf("Expected Energy Consumption: %.2f kW\n", facilities[i].energyConsumption);
        printf("Available Energy: %.2f kW\n", facilities[i].availableEnergy);
        if (facilities[i].availableEnergy < facilities[i].energyConsumption) {
            printf("Warning: Insufficient energy for %s!\n", facilities[i].name);
        }
    }
}

void simulateResourceAllocation(Facility *facilities) {
    printf("\nSimulating resource allocation based on energy consumption...\n");
    
    double totalConsumption = 0.0;
    for (int i = 0; i < NUM_FACILITIES; i++) {
        totalConsumption += facilities[i].energyConsumption;
    }

    for (int i = 0; i < NUM_FACILITIES; i++) {
        facilities[i].resourceAllocation = (facilities[i].energyConsumption / totalConsumption) * 100; // Allocation as a percentage
        facilities[i].availableEnergy -= facilities[i].energyConsumption; // Decrease available energy as it's consumed
    }
}

void displayFacilities(Facility *facilities) {
    printf("\n=== Facility Energy Status ===\n");
    printf("%-25s %-25s %-25s %-25s\n", "Facility Name", "Energy Consumption (kW)", "Available Energy (kW)", "Resource Allocation (%)");
    
    for (int i = 0; i < NUM_FACILITIES; i++) {
        printf("%-25s %-25.2f %-25.2f %-25.2f\n", 
               facilities[i].name, 
               facilities[i].energyConsumption, 
               facilities[i].availableEnergy, 
               facilities[i].resourceAllocation);
    }
    
    printf("\n=== End of Report ===\n");
}