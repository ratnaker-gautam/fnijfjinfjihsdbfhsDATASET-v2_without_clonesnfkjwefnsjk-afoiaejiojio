//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define MAX_DATA 100

struct temperature_data {
    float temperature;
    time_t timestamp;
};

int main(int argc, char *argv[]) {
    FILE *data_file;
    struct temperature_data data[MAX_DATA];
    int data_count = 0;
    char input_buffer[1024];
    char *token;

    // Open data file for reading
    data_file = fopen("temperature_data.txt", "r");
    if (data_file == NULL) {
        printf("Error opening data file.\n");
        exit(1);
    }

    // Read temperature data from file
    while (fgets(input_buffer, sizeof(input_buffer), data_file)!= NULL) {
        token = strtok(input_buffer, ",");
        data[data_count].temperature = atof(token);
        token = strtok(NULL, ",");
        data[data_count].timestamp = atoi(token);
        data_count++;
        if (data_count >= MAX_DATA) {
            printf("Maximum data limit reached.\n");
            break;
        }
    }

    // Close data file
    fclose(data_file);

    // Display temperature data
    printf("Temperature Data:\n");
    printf("-----------------\n");
    printf("Time\tTemperature\n");
    for (int i = 0; i < data_count; i++) {
        printf("%s\t%f\n", ctime(&data[i].timestamp), data[i].temperature);
    }

    return 0;
}