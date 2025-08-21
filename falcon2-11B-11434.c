//Falcon2-11B DATASET v1.0 Category: Online Examination System ; Style: irregular
#include <stdio.h>
#include <string.h>

// Define a structure to hold student information
struct Student {
    char name[50];
    int age;
    char roll_no[10];
    char gender;
    int course;
    int marks;
};

// Define a structure to hold question information
struct Question {
    char question[100];
    char options[4][50];
    int correct_option;
};

// Define a structure to hold exam information
struct Exam {
    char title[50];
    int num_questions;
    int num_students;
    struct Student students[10];
    struct Question questions[10];
    int total_marks;
};

// Function to display student information
void display_student_info(struct Student student) {
    printf("Name: %s\n", student.name);
    printf("Age: %d\n", student.age);
    printf("Roll No: %s\n", student.roll_no);
    printf("Gender: %c\n", student.gender);
    printf("Course: %d\n", student.course);
    printf("Marks: %d\n", student.marks);
}

// Function to display question information
void display_question_info(struct Question question) {
    printf("Question: %s\n", question.question);
    printf("Options:\n");
    for (int i = 0; i < 4; i++) {
        printf("%s %d\n", question.options[i], i + 1);
    }
    printf("Correct option: %d\n", question.correct_option);
}

// Function to display exam information
void display_exam_info(struct Exam exam) {
    printf("Title: %s\n", exam.title);
    printf("Number of questions: %d\n", exam.num_questions);
    printf("Number of students: %d\n", exam.num_students);
    printf("Students:\n");
    for (int i = 0; i < exam.num_students; i++) {
        display_student_info(exam.students[i]);
        printf("\n");
    }
    printf("Questions:\n");
    for (int i = 0; i < exam.num_questions; i++) {
        display_question_info(exam.questions[i]);
        printf("\n");
    }
    printf("Total marks: %d\n", exam.total_marks);
}

int main() {
    // Create exam object
    struct Exam exam;
    strcpy(exam.title, "C Online Examination System");
    exam.num_questions = 10;
    exam.num_students = 5;

    // Create student objects
    struct Student student1 = {
       .name = "John Doe",
       .age = 20,
       .roll_no = "12345",
       .gender = 'M',
       .course = 1,
       .marks = 80,
    };
    struct Student student2 = {
       .name = "Jane Smith",
       .age = 22,
       .roll_no = "54321",
       .gender = 'F',
       .course = 2,
       .marks = 90,
    };
    struct Student student3 = {
       .name = "Bob Johnson",
       .age = 18,
       .roll_no = "67890",
       .gender = 'M',
       .course = 3,
       .marks = 70,
    };
    struct Student student4 = {
       .name = "Alice Williams",
       .age = 19,
       .roll_no = "98765",
       .gender = 'F',
       .course = 4,
       .marks = 85,
    };
    struct Student student5 = {
       .name = "Mike Brown",
       .age = 21,
       .roll_no = "12345",
       .gender = 'M',
       .course = 5,
       .marks = 60,
    };

    // Create question objects
    struct Question question1 = {
       .question = "What is the capital of India?",
       .options[0] = "New Delhi",
       .options[1] = "Mumbai",
       .options[2] = "Kolkata",
       .options[3] = "Chennai",
       .correct_option = 0,
    };
    struct Question question2 = {
       .question = "What is the largest country in the world?",
       .options[0] = "China",
       .options[1] = "Russia",
       .options[2] = "United States",
       .options[3] = "Canada",
       .correct_option = 1,
    };
    struct Question question3 = {
       .question = "What is the smallest planet in our solar system?",
       .options[0] = "Mercury",
       .options[1] = "Venus",
       .options[2] = "Earth",
       .options[3] = "Mars",
       .correct_option = 2,
    };
    struct Question question4 = {
       .question = "What is the chemical symbol for gold?",
       .options[0] = "Au",
       .options[1] = "Ag",
       .options[2] = "Pt",
       .options[3] = "H",
       .correct_option = 3,
    };
    struct Question question5 = {
       .question = "What is the atomic number of oxygen?",
       .options[0] = "6",
       .options[1] = "7",
       .options[2] = "8",
       .options[3] = "9",
       .correct_option = 4,
    };

    // Create exam object
    exam.students[0] = student1;
    exam.students[1] = student2;
    exam.students[2] = student3;
    exam.students[3] = student4;
    exam.students[4] = student5;
    exam.questions[0] = question1;
    exam.questions[1] = question2;
    exam.questions[2] = question3;
    exam.questions[3] = question4;
    exam.questions[4] = question5;
    exam.total_marks = 100;

    // Display exam information
    printf("Online Examination System:\n");
    printf("Title: %s\n", exam.title);
    printf("Number of questions: %d\n", exam.num_questions);
    printf("Number of students: %d\n", exam.num_students);
    printf("Students:\n");
    for (int i = 0; i < exam.num_students; i++) {
        display_student_info(exam.students[i]);
        printf("\n");
    }
    printf("Questions:\n");
    for (int i = 0; i < exam.num_questions; i++) {
        display_question_info(exam.questions[i]);
        printf("\n");
    }
    printf("Total marks: %d\n", exam.total_marks);

    return 0;
}