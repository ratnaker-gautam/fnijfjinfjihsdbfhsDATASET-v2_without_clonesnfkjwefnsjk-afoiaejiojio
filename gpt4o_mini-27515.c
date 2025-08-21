//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_DISEASE_LENGTH 50
#define MAX_DISEASE_COUNT 100

typedef struct {
    char disease[MAX_DISEASE_LENGTH];
    int count;
} DiseaseCount;

void process_patient_data(const char *input_file, const char *output_file);
void find_most_common_disease(DiseaseCount *disease_counts, int total_diseases, char *common_disease);
double calculate_average_age(int *ages, int total_patients);

int main(int argc, char *argv[]) {
    const char *input_file = "patients.csv";
    const char *output_file = "output.txt";

    // Check for command line arguments
    if (argc == 3) {
        input_file = argv[1];
        output_file = argv[2];
    }

    // Process patient data
    process_patient_data(input_file, output_file);

    return 0;
}

void process_patient_data(const char *input_file, const char *output_file) {
    FILE *file = fopen(input_file, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int ages[100];
    int age_count = 0;
    DiseaseCount disease_counts[MAX_DISEASE_COUNT] = {0};
    int disease_count = 0;

    // Read data line by line
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, ",");
        if (!token) continue;  // Skip invalid line
        ages[age_count++] = atoi(token);  // First column is age

        token = strtok(NULL, ",");
        if (token) {
            // Second column is disease
            int found = 0;
            for (int i = 0; i < disease_count; i++) {
                if (strcmp(disease_counts[i].disease, token) == 0) {
                    disease_counts[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found && disease_count < MAX_DISEASE_COUNT) {
                strcpy(disease_counts[disease_count].disease, token);
                disease_counts[disease_count].count = 1;
                disease_count++;
            }
        }
    }
    fclose(file);

    // Calculate average age
    double average_age = calculate_average_age(ages, age_count);

    // Find most common disease
    char common_disease[MAX_DISEASE_LENGTH];
    find_most_common_disease(disease_counts, disease_count, common_disease);

    // Write results to output file
    FILE *output = fopen(output_file, "w");
    if (!output) {
        perror("Error opening output file");
        exit(EXIT_FAILURE);
    }
    fprintf(output, "Average Age: %.2f\n", average_age);
    fprintf(output, "Most Common Disease: %s\n", common_disease);
    fclose(output);
}

double calculate_average_age(int *ages, int total_patients) {
    if (total_patients == 0) return 0.0;
    int sum = 0;
    for (int i = 0; i < total_patients; i++) {
        sum += ages[i];
    }
    return (double)sum / total_patients;
}

void find_most_common_disease(DiseaseCount *disease_counts, int total_diseases, char *common_disease) {
    int max_count = 0;
    for (int i = 0; i < total_diseases; i++) {
        if (disease_counts[i].count > max_count) {
            max_count = disease_counts[i].count;
            strcpy(common_disease, disease_counts[i].disease);
        }
    }
}