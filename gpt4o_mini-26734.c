//GPT-4o-mini DATASET v1.0 Category: Unit converter ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define MAX_CONVERSIONS 10

enum UnitType { LENGTH, WEIGHT, TEMPERATURE };

typedef struct {
    char *unit_name;
    double conversion_factor; // To convert from base unit
} Unit;

typedef struct {
    char *name;
    Unit units[MAX_CONVERSIONS];
    int count;
} ConversionCategory;

void init_length_units(ConversionCategory *length);
void init_weight_units(ConversionCategory *weight);
void init_temperature_units(ConversionCategory *temp);
void display_menu(const ConversionCategory categories[], int count);
int select_category();
void perform_conversion(ConversionCategory *category);
double convert(double value, double factor);

int main() {
    // Defining the categories of units
    ConversionCategory categories[3];
    
    init_length_units(&categories[0]);
    init_weight_units(&categories[1]);
    init_temperature_units(&categories[2]);

    int category_count = sizeof(categories) / sizeof(categories[0]);
    while (1) {
        display_menu(categories, category_count);
        int selection = select_category();

        if (selection == -1) {
            printf("Exiting the unit converter. Thank you!\n");
            break;
        } else if (selection >= 0 && selection < category_count) {
            perform_conversion(&categories[selection]);
        } else {
            printf("Invalid selection. Please try again.\n");
        }
    }

    return 0;
}

void init_length_units(ConversionCategory *length) {
    length->name = "Length";
    length->count = 3;
    length->units[0] = (Unit){"Meters", 1.0}; // base unit
    length->units[1] = (Unit){"Kilometers", 1000.0};
    length->units[2] = (Unit){"Miles", 1609.34};
}

void init_weight_units(ConversionCategory *weight) {
    weight->name = "Weight";
    weight->count = 3;
    weight->units[0] = (Unit){"Kilograms", 1.0}; // base unit
    weight->units[1] = (Unit){"Grams", 0.001};
    weight->units[2] = (Unit){"Pounds", 0.453592};
}

void init_temperature_units(ConversionCategory *temp) {
    temp->name = "Temperature";
    temp->count = 2;
    temp->units[0] = (Unit){"Celsius", 1.0}; // base unit
    temp->units[1] = (Unit){"Fahrenheit", 1.0 / 1.8000};
}

void display_menu(const ConversionCategory categories[], int count) {
    printf("\n====== Unit Converter ======\n");
    for (int i = 0; i < count; i++) {
        printf("[%d] %s\n", i, categories[i].name);
    }
    printf("[x] Exit\n");
    printf("Select a conversion category: ");
}

int select_category() {
    char input[10];
    fgets(input, sizeof(input), stdin);

    if (input[0] == 'x') {
        return -1; // exit option
    }

    return atoi(input);
}

void perform_conversion(ConversionCategory *category) {
    double value;
    printf("Enter the value in %s (base unit is %s): ", category->units[0].unit_name, category->units[0].unit_name);
    scanf("%lf", &value);

    printf("Convert to:\n");
    for (int i = 0; i < category->count; i++) {
        printf("[%d] %s\n", i, category->units[i].unit_name);
    }

    int target;
    printf("Select target unit: ");
    scanf("%d", &target);
    
    if (target < 0 || target >= category->count) {
        printf("Invalid unit selection! Returning to main menu.\n");
        return;
    }

    double converted_value = convert(value, category->units[target].conversion_factor / category->units[0].conversion_factor);
    printf("%.2lf %s = %.2lf %s\n", value, category->units[0].unit_name, converted_value, category->units[target].unit_name);
}

double convert(double value, double factor) {
    return value * factor;
}