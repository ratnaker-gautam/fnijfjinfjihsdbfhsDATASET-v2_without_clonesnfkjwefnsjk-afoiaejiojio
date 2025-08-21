//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: scientific
#include <stdio.h>
#include <math.h>

// Function to calculate mean
double calculate_mean(double *data, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += data[i];
    }
    return sum / n;
}

// Function to calculate standard deviation
double calculate_stddev(double *data, int n) {
    double mean = calculate_mean(data, n);
    double sum_squared_diff = 0.0;
    for (int i = 0; i < n; i++) {
        sum_squared_diff += pow(data[i] - mean, 2);
    }
    return sqrt(sum_squared_diff / n);
}

// Function to calculate variance
double calculate_variance(double *data, int n) {
    double mean = calculate_mean(data, n);
    double sum_squared_diff = 0.0;
    for (int i = 0; i < n; i++) {
        sum_squared_diff += pow(data[i] - mean, 2);
    }
    return sum_squared_diff / n;
}

// Function to calculate covariance between two datasets
double calculate_covariance(double *data1, double *data2, int n) {
    double mean1 = calculate_mean(data1, n);
    double mean2 = calculate_mean(data2, n);
    double covariance = 0.0;

    for (int i = 0; i < n; i++) {
        covariance += (data1[i] - mean1) * (data2[i] - mean2);
    }
    return covariance / n;
}

// Function to compute correlation coefficient
double calculate_correlation(double *data1, double *data2, int n) {
    double covariance = calculate_covariance(data1, data2, n);
    double stddev1 = calculate_stddev(data1, n);
    double stddev2 = calculate_stddev(data2, n);
    
    return covariance / (stddev1 * stddev2);
}

// Function to display results
void display_results(double mean, double stddev, double variance, double correlation) {
    printf("Statistical Results:\n");
    printf("--------------------\n");
    printf("Mean: %.4f\n", mean);
    printf("Standard Deviation: %.4f\n", stddev);
    printf("Variance: %.4f\n", variance);
    printf("Correlation Coefficient: %.4f\n", correlation);
}

// Main function
int main() {
    int n;

    printf("Enter the number of data points: ");
    scanf("%d", &n);

    double data1[n], data2[n];

    printf("Enter data points for Dataset 1:\n");
    for (int i = 0; i < n; i++) {
        printf("Data point %d: ", i + 1);
        scanf("%lf", &data1[i]);
    }

    printf("Enter data points for Dataset 2:\n");
    for (int i = 0; i < n; i++) {
        printf("Data point %d: ", i + 1);
        scanf("%lf", &data2[i]);
    }

    double mean1 = calculate_mean(data1, n);
    double stddev1 = calculate_stddev(data1, n);
    double variance1 = calculate_variance(data1, n);
    
    double mean2 = calculate_mean(data2, n);
    double stddev2 = calculate_stddev(data2, n);
    double variance2 = calculate_variance(data2, n);
    
    double correlation = calculate_correlation(data1, data2, n);

    display_results(mean1, stddev1, variance1, correlation);
    printf("\n");
    display_results(mean2, stddev2, variance2, correlation);

    return 0;
}