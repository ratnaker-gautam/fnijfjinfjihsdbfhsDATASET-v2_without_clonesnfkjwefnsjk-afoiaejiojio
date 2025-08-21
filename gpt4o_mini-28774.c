//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARS 100
#define MAX_LINE_LENGTH 256

typedef struct {
    char make[50];
    char model[50];
    int year;
    int mileage;
    float price;
} Car;

void read_data(const char *filename, Car cars[], int *count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    // Skip header line
    fgets(line, sizeof(line), file);

    *count = 0;
    while (fgets(line, sizeof(line), file) && *count < MAX_CARS) {
        sscanf(line, "%49[^,],%49[^,],%d,%d,%f",
               cars[*count].make,
               cars[*count].model,
               &cars[*count].year,
               &cars[*count].mileage,
               &cars[*count].price);
        (*count)++;
    }

    fclose(file);
}

void print_cars(const Car cars[], int count) {
    printf("List of Cars:\n");
    printf("%-20s %-20s %-10s %-10s %-10s\n", "Make", "Model", "Year", "Mileage", "Price");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-20s %-20s %-10d %-10d %-10.2f\n",
               cars[i].make,
               cars[i].model,
               cars[i].year,
               cars[i].mileage,
               cars[i].price);
    }
}

void filter_cars_by_price(const Car cars[], int count, float max_price) {
    printf("\nCars under price %.2f:\n", max_price);
    printf("%-20s %-20s %-10s %-10s %-10s\n", "Make", "Model", "Year", "Mileage", "Price");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        if (cars[i].price < max_price) {
            printf("%-20s %-20s %-10d %-10d %-10.2f\n",
                   cars[i].make,
                   cars[i].model,
                   cars[i].year,
                   cars[i].mileage,
                   cars[i].price);
        }
    }
}

void find_oldest_car(const Car cars[], int count) {
    int oldest_index = 0;
    for (int i = 1; i < count; i++) {
        if (cars[i].year < cars[oldest_index].year) {
            oldest_index = i;
        }
    }

    printf("\nOldest Car:\n");
    printf("%-20s %-20s %-10d %-10d %-10.2f\n",
           cars[oldest_index].make,
           cars[oldest_index].model,
           cars[oldest_index].year,
           cars[oldest_index].mileage,
           cars[oldest_index].price);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <datafile.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Car cars[MAX_CARS];
    int car_count = 0;

    read_data(argv[1], cars, &car_count);
    print_cars(cars, car_count);
    filter_cars_by_price(cars, car_count, 20000.0);
    find_oldest_car(cars, car_count);

    return EXIT_SUCCESS;
}