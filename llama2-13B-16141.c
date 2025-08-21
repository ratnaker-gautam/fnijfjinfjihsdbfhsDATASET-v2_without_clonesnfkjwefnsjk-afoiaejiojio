//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STR_LEN 100
#define MAX_DATA_POINTS 1000

// Structure to hold one data point
typedef struct {
    double x;
    double y;
} data_point_t;

// Array to store all data points
data_point_t data_points[MAX_DATA_POINTS];

// Function to read data from a file
void read_data(const char* file_name) {
    // Open file in read mode
    FILE* file = fopen(file_name, "r");
    
    // Check if file open failed
    if (!file) {
        printf("Error: Could not open file %s\n", file_name);
        return;
    }
    
    // Read data from file into array
    char line[MAX_STR_LEN];
    int i = 0;
    while (fgets(line, MAX_STR_LEN, file)) {
        // Ignore comments and empty lines
        if (line[0] == '#' || strlen(line) == 0) {
            continue;
        }
        
        // Parse data point from line
        double x, y;
        sscanf(line, "%lf %lf", &x, &y);
        
        // Add data point to array
        data_points[i].x = x;
        data_points[i].y = y;
        
        // Increment index
        i++;
    }
    
    // Close file
    fclose(file);
}

// Function to print data points
void print_data(void) {
    int i;
    for (i = 0; i < MAX_DATA_POINTS; i++) {
        printf("%.2lf,%.2lf\n", data_points[i].x, data_points[i].y);
    }
}

// Function to mine data
void mine_data(void) {
    // Calculate mean and standard deviation of x and y coordinates
    double mean_x = 0, mean_y = 0, std_dev_x = 0, std_dev_y = 0;
    for (int i = 0; i < MAX_DATA_POINTS; i++) {
        mean_x += data_points[i].x;
        mean_y += data_points[i].y;
        std_dev_x += pow(data_points[i].x - mean_x, 2);
        std_dev_y += pow(data_points[i].y - mean_y, 2);
    }
    mean_x /= MAX_DATA_POINTS;
    mean_y /= MAX_DATA_POINTS;
    std_dev_x = sqrt(std_dev_x / MAX_DATA_POINTS);
    std_dev_y = sqrt(std_dev_y / MAX_DATA_POINTS);
    
    // Print mean and standard deviation
    printf("Mean x:%.2lf\n", mean_x);
    printf("Mean y:%.2lf\n", mean_y);
    printf("Standard deviation x:%.2lf\n", std_dev_x);
    printf("Standard deviation y:%.2lf\n", std_dev_y);
}

int main(void) {
    // Read data from file
    read_data("data.txt");
    
    // Mine data
    mine_data();
    
    // Print data points
    print_data();
    
    return 0;
}