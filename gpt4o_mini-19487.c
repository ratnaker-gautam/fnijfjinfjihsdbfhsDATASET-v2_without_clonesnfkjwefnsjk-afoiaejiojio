//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_DATA_POINTS 1000
#define MAX_FEATURES 10

typedef struct {
    char feature_names[MAX_FEATURES][20];
    float data[MAX_DATA_POINTS][MAX_FEATURES];
    int num_data_points;
    int num_features;
} Dataset;

void initialize_dataset(Dataset *dataset, int features) {
    dataset->num_data_points = 0;
    dataset->num_features = features;
    for (int i = 0; i < features; i++) {
        sprintf(dataset->feature_names[i], "Feature%d", i + 1);
    }
}

void load_data(Dataset *dataset, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fgets(dataset->data[dataset->num_data_points], MAX_LINE_LENGTH, file) != NULL) {
        char *token = strtok(dataset->data[dataset->num_data_points], ",");
        int feature_index = 0;

        while (token != NULL && feature_index < dataset->num_features) {
            dataset->data[dataset->num_data_points][feature_index] = atof(token);
            token = strtok(NULL, ",");
            feature_index++;
        }
        
        dataset->num_data_points++;
    }

    fclose(file);
}

void print_dataset(const Dataset *dataset) {
    printf("Loaded Dataset:\n");
    for (int i = 0; i < dataset->num_features; i++) {
        printf("%s\t", dataset->feature_names[i]);
    }
    printf("\n");

    for (int i = 0; i < dataset->num_data_points; i++) {
        for (int j = 0; j < dataset->num_features; j++) {
            printf("%.2f\t", dataset->data[i][j]);
        }
        printf("\n");
    }
}

void calculate_mean(const Dataset *dataset, float *means) {
    for (int j = 0; j < dataset->num_features; j++) {
        means[j] = 0.0;
        for (int i = 0; i < dataset->num_data_points; i++) {
            means[j] += dataset->data[i][j];
        }
        means[j] /= dataset->num_data_points;
    }
}

void calculate_correlation(const Dataset *dataset, float **correlation_matrix) {
    for (int i = 0; i < dataset->num_features; i++) {
        for (int j = 0; j < dataset->num_features; j++) {
            float covariance = 0.0;
            float stddev_x = 0.0;
            float stddev_y = 0.0;

            for (int k = 0; k < dataset->num_data_points; k++) {
                covariance += (dataset->data[k][i] - correlation_matrix[0][i]) * 
                              (dataset->data[k][j] - correlation_matrix[0][j]);
            }

            for (int k = 0; k < dataset->num_data_points; k++) {
                stddev_x += (dataset->data[k][i] - correlation_matrix[0][i]) * 
                            (dataset->data[k][i] - correlation_matrix[0][i]);
                stddev_y += (dataset->data[k][j] - correlation_matrix[0][j]) * 
                            (dataset->data[k][j] - correlation_matrix[0][j]);
            }

            if (stddev_x == 0 || stddev_y == 0) {
                correlation_matrix[i][j] = 0.0;
            } else {
                correlation_matrix[i][j] = covariance / (dataset->num_data_points * sqrt(stddev_x) * sqrt(stddev_y));
            }
        }
    }
}

void print_correlation_matrix(const float **correlation_matrix, int features) {
    printf("Correlation Matrix:\n");
    for (int i = 0; i < features; i++) {
        for (int j = 0; j < features; j++) {
            printf("%.2f\t", correlation_matrix[i][j]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <data_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Dataset dataset;
    initialize_dataset(&dataset, MAX_FEATURES);
    load_data(&dataset, argv[1]);
    print_dataset(&dataset);

    float means[MAX_FEATURES];
    calculate_mean(&dataset, means);
    
    printf("Means:\n");
    for (int i = 0; i < dataset.num_features; i++) {
        printf("Mean of %s: %.2f\n", dataset.feature_names[i], means[i]);
    }

    float **correlation_matrix = malloc(MAX_FEATURES * sizeof(float *));
    for (int i = 0; i < MAX_FEATURES; i++) {
        correlation_matrix[i] = malloc(MAX_FEATURES * sizeof(float));
    }

    calculate_correlation(&dataset, correlation_matrix);
    print_correlation_matrix((const float **)correlation_matrix, dataset.num_features);

    for (int i = 0; i < MAX_FEATURES; i++) {
        free(correlation_matrix[i]);
    }
    free(correlation_matrix);

    return EXIT_SUCCESS;
}