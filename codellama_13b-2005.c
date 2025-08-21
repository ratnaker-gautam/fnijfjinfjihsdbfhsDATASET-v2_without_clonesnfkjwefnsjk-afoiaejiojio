//Code Llama-13B DATASET v1.0 Category: Temperature monitor ; Style: imaginative
#include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    // Define a structure to store temperature data
    typedef struct {
        int year;
        int month;
        int day;
        int hour;
        int minute;
        float temperature;
    } TemperatureData;

    // Function to add a new temperature reading to the data structure
    void addTemperatureReading(TemperatureData *data, int year, int month, int day, int hour, int minute, float temperature) {
        // Check if the data structure is full
        if (data->year == 0) {
            // If it's empty, initialize it
            data->year = year;
            data->month = month;
            data->day = day;
            data->hour = hour;
            data->minute = minute;
            data->temperature = temperature;
        } else {
            // If it's not empty, add the new reading to the end
            TemperatureData new_data;
            new_data.year = year;
            new_data.month = month;
            new_data.day = day;
            new_data.hour = hour;
            new_data.minute = minute;
            new_data.temperature = temperature;

            // Add the new data to the end of the structure
            data->year = new_data.year;
            data->month = new_data.month;
            data->day = new_data.day;
            data->hour = new_data.hour;
            data->minute = new_data.minute;
            data->temperature = new_data.temperature;
        }
    }

    // Function to print the temperature data
    void printTemperatureData(TemperatureData *data) {
        printf("Year: %d\n", data->year);
        printf("Month: %d\n", data->month);
        printf("Day: %d\n", data->day);
        printf("Hour: %d\n", data->hour);
        printf("Minute: %d\n", data->minute);
        printf("Temperature: %.2f\n", data->temperature);
    }

    int main() {
        // Initialize the temperature data structure
        TemperatureData data;
        data.year = 0;
        data.month = 0;
        data.day = 0;
        data.hour = 0;
        data.minute = 0;
        data.temperature = 0.0;

        // Add some temperature readings to the data structure
        addTemperatureReading(&data, 2022, 3, 15, 12, 30, 25.0);
        addTemperatureReading(&data, 2022, 3, 15, 13, 0, 26.0);
        addTemperatureReading(&data, 2022, 3, 15, 14, 30, 27.0);
        addTemperatureReading(&data, 2022, 3, 15, 15, 0, 28.0);

        // Print the temperature data
        printTemperatureData(&data);

        return 0;
    }