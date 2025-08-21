//GPT-4o-mini DATASET v1.0 Category: Unit converter ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define MAX_UNITS 100

typedef struct {
    char name[50];
    double conversion_factor;
} Unit;

// Function prototypes
void displayWelcomeMessage();
void displayMenu();
void convertUnits(Unit units[], int count);
void addUnit(Unit units[], int *count);
void displayUnits(Unit units[], int count);
double convert(double value, double factor);

int main() {
    Unit units[MAX_UNITS];
    int unitCount = 0;
    int choice;

    displayWelcomeMessage();
    
    // Predefined units
    Unit predefinedUnits[] = {
        {"Meter", 1.0},
        {"Kilometer", 1000.0},
        {"Centimeter", 0.01},
        {"Millimeter", 0.001},
        {"Mile", 1609.34},
        {"Yard", 0.9144},
        {"Foot", 0.3048},
        {"Inch", 0.0254},
        {"Liter", 1.0},
        {"Milliliter", 0.001},
        {"Gallon", 3.78541},
        {"Pound", 0.453592},
        {"Kilogram", 1.0},
    };

    // Initialize the unit count with predefined units
    unitCount = sizeof(predefinedUnits) / sizeof(predefinedUnits[0]);
    for (int i = 0; i < unitCount; i++) {
        units[i] = predefinedUnits[i];
    }

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                convertUnits(units, unitCount);
                break;
            case 2:
                addUnit(units, &unitCount);
                break;
            case 3:
                displayUnits(units, unitCount);
                break;
            case 4:
                printf("Exiting program. Thank you for using the visionary unit converter!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

void displayWelcomeMessage() {
    printf("================================\n");
    printf("   Welcome to Visionary Unit    \n");
    printf("         Converter Program       \n");
    printf("================================\n");
}

void displayMenu() {
    printf("\nPlease choose an option:\n");
    printf("1. Convert Units\n");
    printf("2. Add New Unit\n");
    printf("3. Display Available Units\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
}

void convertUnits(Unit units[], int count) {
    double value;
    int fromUnitIndex, toUnitIndex;

    printf("Enter the value to convert: ");
    scanf("%lf", &value);
    
    printf("Available units for conversion:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, units[i].name);
    }
    
    printf("Enter the number of the unit you are converting from: ");
    scanf("%d", &fromUnitIndex);
    
    printf("Enter the number of the unit you are converting to: ");
    scanf("%d", &toUnitIndex);
    
    if (fromUnitIndex < 1 || fromUnitIndex > count || toUnitIndex < 1 || toUnitIndex > count) {
        printf("Invalid unit selection. Please try again.\n");
        return;
    }
    
    double convertedValue = convert(value, units[toUnitIndex - 1].conversion_factor / units[fromUnitIndex - 1].conversion_factor);
    printf("%.2f %s is equal to %.2f %s\n", value, units[fromUnitIndex - 1].name, convertedValue, units[toUnitIndex - 1].name);
}

void addUnit(Unit units[], int *count) {
    if (*count >= MAX_UNITS) {
        printf("Cannot add more units. Maximum limit reached.\n");
        return;
    }
    
    Unit newUnit;
    printf("Enter the name of the new unit: ");
    scanf("%s", newUnit.name);
    printf("Enter the conversion factor of %s to Meter: ", newUnit.name);
    scanf("%lf", &newUnit.conversion_factor);
    
    units[*count] = newUnit;
    (*count)++;
    printf("New unit %s added successfully!\n", newUnit.name);
}

void displayUnits(Unit units[], int count) {
    printf("\nAvailable Units:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s (Conversion factor: %.6f to meter)\n", i + 1, units[i].name, units[i].conversion_factor);
    }
}

double convert(double value, double factor) {
    return value * factor;
}