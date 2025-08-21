//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_DATA_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    double score;
} Student;

void write_data_to_file(const char *filename, Student *students, int count) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Unable to open file for writing");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %.2f\n", students[i].name, students[i].score);
    }

    fclose(file);
}

void read_data_from_file(const char *filename, Student **students, int *count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file for reading");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    *students = malloc(sizeof(Student) * MAX_DATA_LENGTH);
    while (fscanf(file, "%s %lf", (*students)[*count].name, &(*students)[*count].score) != EOF) {
        (*count)++;
    }

    fclose(file);
}

void calculate_statistics(Student *students, int count, double *mean, double *median, double *std_dev) {
    double sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += students[i].score;
    }
    *mean = sum / count;

    // Sort scores for median calculation
    double *scores = malloc(sizeof(double) * count);
    for (int i = 0; i < count; i++) {
        scores[i] = students[i].score;
    }
    
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (scores[i] > scores[j]) {
                double temp = scores[i];
                scores[i] = scores[j];
                scores[j] = temp;
            }
        }
    }

    if (count % 2 == 0) {
        *median = (scores[count / 2 - 1] + scores[count / 2]) / 2;
    } else {
        *median = scores[count / 2];
    }

    double variance_sum = 0.0;
    for (int i = 0; i < count; i++) {
        variance_sum += (students[i].score - *mean) * (students[i].score - *mean);
    }
    *std_dev = sqrt(variance_sum / count);

    free(scores);
}

void display_statistics(double mean, double median, double std_dev) {
    printf("Statistics:\n");
    printf("Mean: %.2f\n", mean);
    printf("Median: %.2f\n", median);
    printf("Standard Deviation: %.2f\n", std_dev);
}

void free_student_data(Student *students) {
    free(students);
}

int main() {
    const char *filename = "students.txt";
    int count;
    Student *students;

    // Sample data
    Student sample_students[] = {
        {"Alice", 85.5},
        {"Bob", 76.0},
        {"Charlie", 90.0},
        {"David", 65.5},
        {"Eve", 88.0}
    };
    int sample_count = sizeof(sample_students) / sizeof(sample_students[0]);

    // Write data to file
    write_data_to_file(filename, sample_students, sample_count);

    // Read data from file
    read_data_from_file(filename, &students, &count);

    // Calculate statistics
    double mean, median, std_dev;
    calculate_statistics(students, count, &mean, &median, &std_dev);

    // Display statistics
    display_statistics(mean, median, std_dev);

    // Cleanup
    free_student_data(students);
    return 0;
}