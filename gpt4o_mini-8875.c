//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_LINE_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Student;

void read_data(const char *filename, Student students[], int *num_students) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open the file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    *num_students = 0;

    while (fgets(line, sizeof(line), file) && *num_students < MAX_STUDENTS) {
        char *name = strtok(line, ",");
        char *score_str = strtok(NULL, ",");

        if (name && score_str) {
            strncpy(students[*num_students].name, name, MAX_NAME_LENGTH);
            students[*num_students].score = atoi(score_str);
            (*num_students)++;
        }
    }
    fclose(file);
}

void calculate_statistics(Student students[], int num_students, double *average, int *max_score, int *min_score) {
    int total_score = 0;
    *max_score = students[0].score;
    *min_score = students[0].score;

    for (int i = 0; i < num_students; i++) {
        total_score += students[i].score;
        if (students[i].score > *max_score) {
            *max_score = students[i].score;
        }
        if (students[i].score < *min_score) {
            *min_score = students[i].score;
        }
    }
    *average = (double)total_score / num_students;
}

void print_histogram(Student students[], int num_students) {
    int histogram[101] = {0};  // Histogram for scores 0-100
    for (int i = 0; i < num_students; i++) {
        if (students[i].score >= 0 && students[i].score <= 100) {
            histogram[students[i].score]++;
        }
    }

    printf("\nScore Histogram:\n");
    for (int i = 0; i <= 100; i++) {
        if (histogram[i] > 0) {
            printf("%3d | ", i);
            for (int j = 0; j < histogram[i]; j++) {
                printf("*");
            }
            printf("\n");
        }
    }
}

int main() {
    Student students[MAX_STUDENTS];
    int num_students = 0;
    double average;
    int max_score, min_score;

    read_data("scores.csv", students, &num_students);
    calculate_statistics(students, num_students, &average, &max_score, &min_score);

    printf("Number of Students: %d\n", num_students);
    printf("Average Score: %.2f\n", average);
    printf("Maximum Score: %d\n", max_score);
    printf("Minimum Score: %d\n", min_score);

    print_histogram(students, num_students);

    return EXIT_SUCCESS;
}