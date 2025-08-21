//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DATA_POINTS 1000
#define MAX_FEATURES 10
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float features[MAX_FEATURES];
    float label;
} DataPoint;

typedef struct {
    DataPoint data[MAX_DATA_POINTS];
    int num_points;
} DataSet;

void generate_random_data(DataSet *dataSet, int num_points, int num_features) {
    srand(time(NULL));
    dataSet->num_points = num_points;

    for (int i = 0; i < num_points; i++) {
        snprintf(dataSet->data[i].name, MAX_NAME_LEN, "DataPoint_%d", i);
        for (int j = 0; j < num_features; j++) {
            dataSet->data[i].features[j] = (float)(rand() % 100) / 10.0; // Random float between 0 and 10
        }
        dataSet->data[i].label = (rand() % 2); // Random label 0 or 1
    }
}

void display_data_point(DataPoint *dataPoint) {
    printf("Name: %s, Features: [", dataPoint->name);
    for (int j = 0; j < MAX_FEATURES; j++) {
        printf("%0.2f", dataPoint->features[j]);
        if (j < MAX_FEATURES - 1) {
            printf(", ");
        }
    }
    printf("], Label: %0.1f\n", dataPoint->label);
}

void display_data_set(DataSet *dataSet) {
    for (int i = 0; i < dataSet->num_points; i++) {
        display_data_point(&dataSet->data[i]);
    }
}

float calculate_average_label(DataSet *dataSet) {
    float sum = 0.0;
    for (int i = 0; i < dataSet->num_points; i++) {
        sum += dataSet->data[i].label;
    }
    return sum / dataSet->num_points;
}

void filter_data_set(DataSet *dataSet, float threshold, DataSet *filteredSet) {
    filteredSet->num_points = 0;
    for (int i = 0; i < dataSet->num_points; i++) {
        if (dataSet->data[i].label > threshold) {
            filteredSet->data[filteredSet->num_points] = dataSet->data[i];
            filteredSet->num_points++;
        }
    }
}

void save_data_set_to_file(DataSet *dataSet, const char *file_name) {
    FILE *file = fopen(file_name, "w");
    if (file == NULL) {
        perror("Failed to open file");
        return;
    }
    
    for (int i = 0; i < dataSet->num_points; i++) {
        fprintf(file, "%s,", dataSet->data[i].name);
        for (int j = 0; j < MAX_FEATURES; j++) {
            fprintf(file, "%0.2f", dataSet->data[i].features[j]);
            if (j < MAX_FEATURES - 1) {
                fprintf(file, ",");
            }
        }
        fprintf(file, ",%0.1f\n", dataSet->data[i].label);
    }
    fclose(file);
}

int main() {
    DataSet dataSet;
    DataSet filteredSet;
    
    int num_points = 100;
    int num_features = 5;

    // Generate futuristic random dataset
    generate_random_data(&dataSet, num_points, num_features);
    
    printf("Generated Data Set:\n");
    display_data_set(&dataSet);
    
    float avg_label = calculate_average_label(&dataSet);
    printf("Average label: %0.2f\n", avg_label);
    
    // Filter dataset based on a threshold
    float threshold = 0.5;
    filter_data_set(&dataSet, threshold, &filteredSet);
    
    printf("Filtered Data Set (Label > %.1f):\n", threshold);
    display_data_set(&filteredSet);
    
    // Save dataset to a file
    save_data_set_to_file(&filteredSet, "filtered_data.csv");
    
    printf("Filtered data set saved to 'filtered_data.csv'.\n");
    
    return 0;
}