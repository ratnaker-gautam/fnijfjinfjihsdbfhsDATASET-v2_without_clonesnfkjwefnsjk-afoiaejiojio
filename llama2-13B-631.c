//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_GRADES_ARRAY_SIZE 10

typedef struct {
    int student_id;
    int math_grade;
    int english_grade;
    int science_grade;
} student_grades_t;

student_grades_t student_grades[STUDENT_GRADES_ARRAY_SIZE] = {
    {1, 80, 90, 70},
    {2, 70, 85, 65},
    {3, 95, 80, 75},
    {4, 75, 70, 80},
    {5, 80, 75, 85},
    {6, 60, 70, 65},
    {7, 85, 75, 80},
    {8, 70, 75, 85},
    {9, 90, 80, 85},
    {10, 85, 80, 80}
};

void print_student_grades(student_grades_t *grades) {
    int i;
    for (i = 0; i < STUDENT_GRADES_ARRAY_SIZE; i++) {
        printf("%d: %d, %d, %d\n", grades[i].student_id, grades[i].math_grade, grades[i].english_grade, grades[i].science_grade);
    }
}

int main() {
    int i, j, k;
    int math_grade_sum = 0;
    int english_grade_sum = 0;
    int science_grade_sum = 0;
    int total_grade_sum = 0;
    int highest_grade = 0;
    int lowest_grade = 100;

    // Calculate the sum of math, english, and science grades
    for (i = 0; i < STUDENT_GRADES_ARRAY_SIZE; i++) {
        math_grade_sum += student_grades[i].math_grade;
        english_grade_sum += student_grades[i].english_grade;
        science_grade_sum += student_grades[i].science_grade;
        total_grade_sum += student_grades[i].math_grade + student_grades[i].english_grade + student_grades[i].science_grade;
    }

    // Find the highest and lowest grades
    for (i = 0; i < STUDENT_GRADES_ARRAY_SIZE; i++) {
        if (student_grades[i].math_grade > highest_grade) {
            highest_grade = student_grades[i].math_grade;
        }
        if (student_grades[i].math_grade < lowest_grade) {
            lowest_grade = student_grades[i].math_grade;
        }
    }

    // Print the results
    printf("Student Grades:\n");
    print_student_grades(student_grades);
    printf("\n");
    printf("Math Grade Sum: %d\n", math_grade_sum);
    printf("English Grade Sum: %d\n", english_grade_sum);
    printf("Science Grade Sum: %d\n", science_grade_sum);
    printf("Total Grade Sum: %d\n", total_grade_sum);
    printf("Highest Grade: %d\n", highest_grade);
    printf("Lowest Grade: %d\n", lowest_grade);

    return 0;
}