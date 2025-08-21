//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Function definitions
size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata);
void process_response(const char *response);
void calculate_statistics(int *data, size_t size, double *mean, double *std_dev);

int main(int argc, char *argv[]) {
    // Step 1: Define the equation of the HTTP request
    const char *url = "http://api.example.com/data"; // Example URL
    CURL *curl;
    CURLcode res;
    char *response = (char *)malloc(4096 * sizeof(char)); // Allocate memory for response

    // Initialize the CURL
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        // Step 2: Set the parameters for the CURL request
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)response);
        
        // Step 3: Execute the CURL request
        res = curl_easy_perform(curl);
        
        // Step 4: Check for errors
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            // Process the response here
            process_response(response);
        }
        
        // Clean up
        curl_easy_cleanup(curl);
    }
    
    // Free allocated memory for response
    free(response);
    curl_global_cleanup();
    return 0;
}

// This function handles the response from the HTTP request
size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    // Step 5: Store the data into the response buffer
    strncat(userdata, (char *)ptr, size * nmemb);
    return size * nmemb;
}

// Process the server response and calculate statistics if data is numeric
void process_response(const char *response) {
    // Step 6: Print the raw response
    printf("Response from server:\n%s\n", response);
    
    // Calculate and print mathematical statistics from the response
    char *endptr;
    int data[100];
    size_t count = 0;

    // Assume the response contains numbers separated by commas
    char *token = strtok((char *)response, ",");
    while (token != NULL) {
        data[count++] = (int)strtol(token, &endptr, 10);
        token = strtok(NULL, ",");
    }

    // Step 7: Calculate mean and standard deviation
    double mean, std_dev;
    calculate_statistics(data, count, &mean, &std_dev);

    // Print calculated statistics
    printf("Calculated Mean: %.2f\n", mean);
    printf("Calculated Standard Deviation: %.2f\n", std_dev);
}

// Calculate the mean and standard deviation of an array
void calculate_statistics(int *data, size_t size, double *mean, double *std_dev) {
    double sum = 0.0;
    for (size_t i = 0; i < size; i++) {
        sum += data[i];
    }
    
    *mean = sum / size;
    
    double variance_sum = 0.0;
    for (size_t i = 0; i < size; i++) {
        variance_sum += (data[i] - *mean) * (data[i] - *mean);
    }

    *std_dev = sqrt(variance_sum / size);
}