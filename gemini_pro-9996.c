//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to calculate the mean
double mean(double *arr, int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

// Function to calculate the standard deviation
double stddev(double *arr, int n) {
    double mu = mean(arr, n);
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += pow(arr[i] - mu, 2);
    }
    return sqrt(sum / (n - 1));
}

// Function to calculate the variance
double variance(double *arr, int n) {
    double mu = mean(arr, n);
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += pow(arr[i] - mu, 2);
    }
    return sum / (n - 1);
}

// Function to calculate the covariance
double covariance(double *arr1, double *arr2, int n) {
    double mu1 = mean(arr1, n);
    double mu2 = mean(arr2, n);
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += (arr1[i] - mu1) * (arr2[i] - mu2);
    }
    return sum / (n - 1);
}

// Function to calculate the correlation coefficient
double correlation(double *arr1, double *arr2, int n) {
    double cov = covariance(arr1, arr2, n);
    double stddev1 = stddev(arr1, n);
    double stddev2 = stddev(arr2, n);
    return cov / (stddev1 * stddev2);
}

// Function to summarize a text
void summarize(char *text) {
    // Tokenize the text
    char *tokens[1000];
    int tokenCount = 0;
    char *token = strtok(text, " ");
    while (token != NULL) {
        tokens[tokenCount++] = token;
        token = strtok(NULL, " ");
    }

    // Calculate the mean word length
    double wordLengths[tokenCount];
    for (int i = 0; i < tokenCount; i++) {
        wordLengths[i] = strlen(tokens[i]);
    }
    double meanWordLength = mean(wordLengths, tokenCount);

    // Calculate the standard deviation of word lengths
    double stddevWordLength = stddev(wordLengths, tokenCount);

    // Calculate the variance of word lengths
    double varianceWordLength = variance(wordLengths, tokenCount);

    // Calculate the correlation coefficient between word lengths and token counts
    double correlationWordLengthTokenCount = correlation(wordLengths, tokens, tokenCount);

    // Print the summary
    printf("Summary:\n");
    printf("    Mean word length: %.2f\n", meanWordLength);
    printf("    Standard deviation of word lengths: %.2f\n", stddevWordLength);
    printf("    Variance of word lengths: %.2f\n", varianceWordLength);
    printf("    Correlation coefficient between word lengths and token counts: %.2f\n", correlationWordLengthTokenCount);
}

int main() {
    // Get the text from the user
    char text[1000];
    printf("Enter the text to be summarized:\n");
    fgets(text, 1000, stdin);

    // Summarize the text
    summarize(text);

    return 0;
}