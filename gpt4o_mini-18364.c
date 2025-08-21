//GPT-4o-mini DATASET v1.0 Category: Unit converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX 100

typedef struct {
    char unitFrom[MAX];
    char unitTo[MAX];
    double value;
} ConversionRequest;

void* convert(void* arg) {
    ConversionRequest* request = (ConversionRequest*)arg;
    double result;

    if (strcmp(request->unitFrom, "meters") == 0 && strcmp(request->unitTo, "feet") == 0) {
        result = request->value * 3.28084;
    } else if (strcmp(request->unitFrom, "feet") == 0 && strcmp(request->unitTo, "meters") == 0) {
        result = request->value / 3.28084;
    } else if (strcmp(request->unitFrom, "kilograms") == 0 && strcmp(request->unitTo, "pounds") == 0) {
        result = request->value * 2.20462;
    } else if (strcmp(request->unitFrom, "pounds") == 0 && strcmp(request->unitTo, "kilograms") == 0) {
        result = request->value / 2.20462;
    } else if (strcmp(request->unitFrom, "celsius") == 0 && strcmp(request->unitTo, "fahrenheit") == 0) {
        result = (request->value * 9/5) + 32;
    } else if (strcmp(request->unitFrom, "fahrenheit") == 0 && strcmp(request->unitTo, "celsius") == 0) {
        result = (request->value - 32) * 5/9;
    } else {
        printf("Conversion from %s to %s is not supported.\n", request->unitFrom, request->unitTo);
        pthread_exit(NULL);
    }

    printf("Converted %.2f %s to %.2f %s\n", request->value, request->unitFrom, result, request->unitTo);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX];
    ConversionRequest requests[MAX];
    int numRequests = 0;

    printf("Welcome to the Asynchronous Unit Converter!\n");
    printf("You can convert between meters/feet, kilograms/pounds, and Celsius/Fahrenheit.\n");
    printf("Type 'exit' to quit.\n");

    while (1) {
        char buffer[MAX];
        printf("Enter conversion (format: <value> <unitFrom> <unitTo>): ");
        fgets(buffer, MAX, stdin);

        if (strncmp(buffer, "exit", 4) == 0) {
            break;
        }

        double value;
        char unitFrom[MAX], unitTo[MAX];
        if (sscanf(buffer, "%lf %s %s", &value, unitFrom, unitTo) != 3) {
            printf("Invalid input format. Please try again.\n");
            continue;
        }

        requests[numRequests].value = value;
        strncpy(requests[numRequests].unitFrom, unitFrom, MAX);
        strncpy(requests[numRequests].unitTo, unitTo, MAX);

        if (pthread_create(&threads[numRequests], NULL, convert, (void*)&requests[numRequests]) != 0) {
            printf("Failed to create thread for conversion.\n");
        }

        numRequests++;
        if (numRequests >= MAX) {
            printf("Maximum number of concurrent conversions reached. Please wait...\n");
            for (int i = 0; i < numRequests; i++) {
                pthread_join(threads[i], NULL);
            }
            numRequests = 0; // reset the count after processing
        }
    }

    // Wait for any remaining threads to finish
    for (int i = 0; i < numRequests; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Exiting the unit converter.\n");
    return 0;
}