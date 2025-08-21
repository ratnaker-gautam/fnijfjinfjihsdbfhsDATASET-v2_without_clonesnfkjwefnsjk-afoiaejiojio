//GPT-4o-mini DATASET v1.0 Category: Unit converter ; Style: scientific
#include <stdio.h>

#define MAX_UNITS 10

// Enum for unit types
typedef enum {
    LENGTH,
    WEIGHT,
    TEMPERATURE
} UnitType;

// Structure to hold unit information
typedef struct {
    char name[20];
    double conversion_factor; // Factor to convert to base unit
} Unit;

// Structure to hold unit category
typedef struct {
    char name[20];
    Unit units[MAX_UNITS];
    int unit_count;
} UnitCategory;

// Function prototypes
void initialize_units(UnitCategory *categories);
void display_units(const UnitCategory *categories);
double convert_units(UnitCategory *category, const char *from_unit, const char *to_unit, double value);

int main() {
    UnitCategory categories[3];
    initialize_units(categories);
    
    char from_unit[20], to_unit[20];
    double value, converted_value;
    
    while (1) {
        display_units(categories);
        printf("Select the unit category (0: Length, 1: Weight, 2: Temperature, -1 to exit): ");
        int category_index;
        scanf("%d", &category_index);
        
        if (category_index == -1) {
            printf("Exiting program.\n");
            break;
        }
        
        if (category_index < 0 || category_index >= 3) {
            printf("Invalid category. Please try again.\n");
            continue;
        }
        
        printf("Enter the from unit: ");
        scanf("%s", from_unit);
        printf("Enter the to unit: ");
        scanf("%s", to_unit);
        printf("Enter the value to convert: ");
        scanf("%lf", &value);
        
        converted_value = convert_units(&categories[category_index], from_unit, to_unit, value);
        if (converted_value != -1) {
            printf("%.2lf %s = %.2lf %s\n", value, from_unit, converted_value, to_unit);
        }
    }
    
    return 0;
}

// Initializes unit categories and their associated units
void initialize_units(UnitCategory *categories) {
    // Length units
    snprintf(categories[LENGTH].name, sizeof(categories[LENGTH].name), "Length");
    snprintf(categories[LENGTH].units[0].name, sizeof(categories[LENGTH].units[0].name), "meters");
    categories[LENGTH].units[0].conversion_factor = 1.0; // Base unit
    
    snprintf(categories[LENGTH].units[1].name, sizeof(categories[LENGTH].units[1].name), "kilometers");
    categories[LENGTH].units[1].conversion_factor = 1000.0; // 1 km = 1000 m
    
    snprintf(categories[LENGTH].units[2].name, sizeof(categories[LENGTH].units[2].name), "centimeters");
    categories[LENGTH].units[2].conversion_factor = 0.01; // 1 cm = 0.01 m
    
    snprintf(categories[LENGTH].units[3].name, sizeof(categories[LENGTH].units[3].name), "millimeters");
    categories[LENGTH].units[3].conversion_factor = 0.001; // 1 mm = 0.001 m
    categories[LENGTH].unit_count = 4;

    // Weight units
    snprintf(categories[WEIGHT].name, sizeof(categories[WEIGHT].name), "Weight");
    snprintf(categories[WEIGHT].units[0].name, sizeof(categories[WEIGHT].units[0].name), "grams");
    categories[WEIGHT].units[0].conversion_factor = 1.0; // Base unit
    
    snprintf(categories[WEIGHT].units[1].name, sizeof(categories[WEIGHT].units[1].name), "kilograms");
    categories[WEIGHT].units[1].conversion_factor = 1000.0; // 1 kg = 1000 g
    
    snprintf(categories[WEIGHT].units[2].name, sizeof(categories[WEIGHT].units[2].name), "pounds");
    categories[WEIGHT].units[2].conversion_factor = 453.592; // 1 lb = 453.592 g
    categories[WEIGHT].unit_count = 3;

    // Temperature units
    snprintf(categories[TEMPERATURE].name, sizeof(categories[TEMPERATURE].name), "Temperature");
    snprintf(categories[TEMPERATURE].units[0].name, sizeof(categories[TEMPERATURE].units[0].name), "Celsius");
    categories[TEMPERATURE].units[0].conversion_factor = 1.0; // Base unit
    
    snprintf(categories[TEMPERATURE].units[1].name, sizeof(categories[TEMPERATURE].units[1].name), "Fahrenheit");
    categories[TEMPERATURE].units[1].conversion_factor = 5.0 / 9.0; // Conversion factor
    
    snprintf(categories[TEMPERATURE].units[2].name, sizeof(categories[TEMPERATURE].units[2].name), "Kelvin");
    categories[TEMPERATURE].units[2].conversion_factor = 1.0; // Conversion to Kelvin handled separately
    categories[TEMPERATURE].unit_count = 3;
}

// Displays available unit categories and units
void display_units(const UnitCategory *categories) {
    printf("\nAvailable Unit Categories:\n");
    for (int i = 0; i < 3; i++) {
        printf("%d: %s\n", i, categories[i].name);
        
        for (int j = 0; j < categories[i].unit_count; j++) {
            printf("   - %s\n", categories[i].units[j].name);
        }
    }
}

// Converts between units of the same category
double convert_units(UnitCategory *category, const char *from_unit, const char *to_unit, double value) {
    double from_factor = -1, to_factor = -1;

    // Find the conversion factors for the from_unit and to_unit
    for (int i = 0; i < category->unit_count; i++) {
        if (strcmp(category->units[i].name, from_unit) == 0) {
            from_factor = category->units[i].conversion_factor;
        }
        if (strcmp(category->units[i].name, to_unit) == 0) {
            to_factor = category->units[i].conversion_factor;
        }
    }
    
    // Check if both units were found
    if (from_factor == -1 || to_factor == -1) {
        printf("Invalid units for conversion.\n");
        return -1;
    }

    // Handle temperature conversion specifically
    if (category->name == "Temperature") {
        if (strcmp(from_unit, "Celsius") == 0 && strcmp(to_unit, "Fahrenheit") == 0) {
            return (value * 9.0 / 5.0) + 32.0;
        } else if (strcmp(from_unit, "Fahrenheit") == 0 && strcmp(to_unit, "Celsius") == 0) {
            return (value - 32.0) * 5.0 / 9.0;
        } else if (strcmp(from_unit, "Celsius") == 0 && strcmp(to_unit, "Kelvin") == 0) {
            return value + 273.15;
        } else if (strcmp(from_unit, "Kelvin") == 0 && strcmp(to_unit, "Celsius") == 0) {
            return value - 273.15;
        } else if (strcmp(from_unit, "Fahrenheit") == 0 && strcmp(to_unit, "Kelvin") == 0) {
            return ((value - 32.0) * 5.0 / 9.0) + 273.15;
        } else if (strcmp(from_unit, "Kelvin") == 0 && strcmp(to_unit, "Fahrenheit") == 0) {
            return ((value - 273.15) * 9.0 / 5.0) + 32.0;
        }
    }
    
    // General unit conversion formula
    return value * (to_factor / from_factor);
}