//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DATA_POINTS 100

typedef struct DataPoint {
    int timestamp;
    int heart_rate;
    float temperature;
    char activity_type;
} DataPoint;

DataPoint data_points[MAX_DATA_POINTS];

void initialize_data_points() {
    for (int i = 0; i < MAX_DATA_POINTS; i++) {
        data_points[i].timestamp = -1;
        data_points[i].heart_rate = -1;
        data_points[i].temperature = -1.0f;
        data_points[i].activity_type = '\0';
    }
}

void add_data_point(int timestamp, int heart_rate, float temperature, char activity_type) {
    for (int i = 0; i < MAX_DATA_POINTS; i++) {
        if (data_points[i].timestamp == -1) {
            data_points[i].timestamp = timestamp;
            data_points[i].heart_rate = heart_rate;
            data_points[i].temperature = temperature;
            data_points[i].activity_type = activity_type;
            return;
        }
    }

    printf("Error: Data points array is full.\n");
}

int main() {
    initialize_data_points();

    // Simulate some data points
    add_data_point(123456, 70, 25.0f, 'A');
    add_data_point(123457, 80, 22.0f, 'B');
    add_data_point(123458, 60, 24.0f, 'C');

    // Print data points
    for (int i = 0; i < MAX_DATA_POINTS; i++) {
        if (data_points[i].timestamp != -1) {
            printf("Timestamp: %d, Heart Rate: %d, Temperature: %.2f, Activity Type: %c\n",
                   data_points[i].timestamp,
                   data_points[i].heart_rate,
                   data_points[i].temperature,
                   data_points[i].activity_type);
        }
    }

    return 0;
}