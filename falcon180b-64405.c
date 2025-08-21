//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define data structure for a QoS parameter
typedef struct {
    char name[64];
    int value;
} qos_param_t;

// Function to initialize a QoS parameter
void init_qos_param(qos_param_t *param, char *name, int value) {
    strncpy(param->name, name, 64);
    param->value = value;
}

// Function to print a QoS parameter
void print_qos_param(qos_param_t *param) {
    printf("Name: %s\n", param->name);
    printf("Value: %d\n", param->value);
}

// Function to calculate the average value of an array of integers
int calc_avg(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum / size;
}

// Function to monitor QoS parameters and print a report
void monitor_qos(qos_param_t params[], int num_params) {
    int avg_values[3] = {0};

    // Calculate average values for each QoS parameter
    for (int i = 0; i < num_params; i++) {
        if (strcmp(params[i].name, "Latency") == 0) {
            avg_values[0] = calc_avg(params[i].value, 10);
        } else if (strcmp(params[i].name, "Throughput") == 0) {
            avg_values[1] = calc_avg(params[i].value, 10);
        } else if (strcmp(params[i].name, "Packet Loss") == 0) {
            avg_values[2] = calc_avg(params[i].value, 10);
        }
    }

    // Print QoS report
    printf("QoS Report:\n");
    for (int i = 0; i < num_params; i++) {
        print_qos_param(&params[i]);
        printf("Average value: %d\n", avg_values[i]);
    }
}

int main() {
    // Initialize QoS parameters
    qos_param_t params[3];
    init_qos_param(&params[0], "Latency", 50);
    init_qos_param(&params[1], "Throughput", 1000);
    init_qos_param(&params[2], "Packet Loss", 1);

    // Monitor QoS parameters and print report
    monitor_qos(params, 3);

    return 0;
}