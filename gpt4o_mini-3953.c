//GPT-4o-mini DATASET v1.0 Category: Unit converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_UNITS 10
#define BUF_SIZE 256

typedef struct {
    char unit_name[20];
    double conversion_factor; // Factor to convert to base unit
} Unit;

Unit units[MAX_UNITS];
int unit_count = 0;

pthread_mutex_t lock;

// Function to display available units
void display_units() {
    printf("\nAvailable Units:\n");
    for (int i = 0; i < unit_count; i++) {
        printf("%d. %s\n", i + 1, units[i].unit_name);
    }
}

// Function to convert the measurement
void* convert_measurement(void* arg) {
    char input[BUF_SIZE];
    double value;
    int target_unit_index;
    
    printf("Enter the value to convert: ");
    fgets(input, sizeof(input), stdin);
    sscanf(input, "%lf", &value);

    while (1) {
        printf("Select target unit (1-%d): ", unit_count);
        fgets(input, sizeof(input), stdin);
        sscanf(input, "%d", &target_unit_index);
        
        if (target_unit_index > 0 && target_unit_index <= unit_count) {
            break;
        } else {
            printf("Invalid unit. Please try again.\n");
        }
    }

    pthread_mutex_lock(&lock);

    double converted_value = value * units[target_unit_index - 1].conversion_factor;
    printf("Converted Value: %.2f %s\n", converted_value, units[target_unit_index - 1].unit_name);

    pthread_mutex_unlock(&lock);
    
    return NULL;
}

// Function to initialize units
void initialize_units() {
    strcpy(units[0].unit_name, "Meters");
    units[0].conversion_factor = 1.0; // Base unit

    strcpy(units[1].unit_name, "Kilometers");
    units[1].conversion_factor = 0.001;

    strcpy(units[2].unit_name, "Centimeters");
    units[2].conversion_factor = 100.0;

    strcpy(units[3].unit_name, "Millimeters");
    units[3].conversion_factor = 1000.0;

    strcpy(units[4].unit_name, "Miles");
    units[4].conversion_factor = 0.000621371;

    strcpy(units[5].unit_name, "Yards");
    units[5].conversion_factor = 1.09361;

    strcpy(units[6].unit_name, "Feet");
    units[6].conversion_factor = 3.28084;

    strcpy(units[7].unit_name, "Inches");
    units[7].conversion_factor = 39.3701;

    strcpy(units[8].unit_name, "Nautical Miles");
    units[8].conversion_factor = 0.000539957;

    strcpy(units[9].unit_name, "Light Years");
    units[9].conversion_factor = 1.057e-16;

    unit_count = 10;
}

int main() {
    pthread_mutex_init(&lock, NULL);
    initialize_units();

    while (1) {
        display_units();
        
        pthread_t converter_thread;
        pthread_create(&converter_thread, NULL, convert_measurement, NULL);
        pthread_detach(converter_thread);

        printf("Would you like to convert another measurement? (y/n): ");
        char response[2];
        fgets(response, sizeof(response), stdin);
        if (response[0] != 'y' && response[0] != 'Y') {
            break;
        }
    }

    pthread_mutex_destroy(&lock);
    printf("Thank you for using the unit converter!\n");
    return 0;
}