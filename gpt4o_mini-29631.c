//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_QUESTIONS 10

typedef struct {
    int id;
    char name[50];
    char password[20];
} Student;

typedef struct {
    char question[256];
    char options[4][100];
    int answer; // index of correct answer (0-3)
} Question;

typedef struct {
    Student students[MAX_STUDENTS];
    int student_count;
    Question questions[MAX_QUESTIONS];
    int question_count;
} ExamSystem;

void init_exam_system(ExamSystem *exam);
void add_student(ExamSystem *exam, int id, const char *name, const char *password);
void add_question(ExamSystem *exam, const char *question, const char *options[], int answer);
int login(Student *student);
void take_exam(ExamSystem *exam, int student_index);
void display_results(int score, int total_questions);

int main() {
    ExamSystem exam;
    init_exam_system(&exam);

    // Add students
    add_student(&exam, 1, "Alice", "pass123");
    add_student(&exam, 2, "Bob", "pass234");

    // Add questions
    const char *options1[] = {"Paris", "London", "Berlin", "Madrid"};
    add_question(&exam, "What is the capital of France?", options1, 0);

    const char *options2[] = {"C", "Python", "Java", "Ruby"};
    add_question(&exam, "Which language is known as a king of programming?", options2, 2);

    const char *options3[] = {"Cat", "Dog", "Elephant", "Tiger"};
    add_question(&exam, "Which animal is known as man's best friend?", options3, 1);

    // Main program loop
    while (1) {
        Student student;
        if (login(&student)) {
            int student_index = -1;

            // Check for student in the system
            for (int i = 0; i < exam.student_count; i++) {
                if (exam.students[i].id == student.id) {
                    student_index = i;
                    break;
                }
            }

            // Student found, start exam
            if (student_index != -1) {
                take_exam(&exam, student_index);
            } else {
                printf("Student not found in the system.\n");
            }
        } else {
            printf("Login failed. Exiting.\n");
            break;
        }
    }

    return 0;
}

void init_exam_system(ExamSystem *exam) {
    exam->student_count = 0;
    exam->question_count = 0;
}

void add_student(ExamSystem *exam, int id, const char *name, const char *password) {
    if (exam->student_count < MAX_STUDENTS) {
        exam->students[exam->student_count].id = id;
        strcpy(exam->students[exam->student_count].name, name);
        strcpy(exam->students[exam->student_count].password, password);
        exam->student_count++;
    } else {
        printf("Max students reached. Cannot add more.\n");
    }
}

void add_question(ExamSystem *exam, const char *question, const char *options[], int answer) {
    if (exam->question_count < MAX_QUESTIONS) {
        strcpy(exam->questions[exam->question_count].question, question);
        for (int i = 0; i < 4; i++) {
            strcpy(exam->questions[exam->question_count].options[i], options[i]);
        }
        exam->questions[exam->question_count].answer = answer;
        exam->question_count++;
    } else {
        printf("Max questions reached. Cannot add more.\n");
    }
}

int login(Student *student) {
    int id;
    char password[20];

    printf("Enter Student ID: ");
    scanf("%d", &id);
    getchar(); // to consume the newline

    printf("Enter Password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // remove the trailing newline

    student->id = id;
    strcpy(student->password, password);

    // Simulated check (for simplicity, in reality check with database or array)
    return (id == 1 && strcmp(password, "pass123") == 0) || (id == 2 && strcmp(password, "pass234") == 0);
}

void take_exam(ExamSystem *exam, int student_index) {
    int score = 0;

    printf("Starting exam for %s (ID: %d)\n", exam->students[student_index].name, exam->students[student_index].id);

    for (int i = 0; i < exam->question_count; i++) {
        printf("Q%d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("   %d. %s\n", j + 1, exam->questions[i].options[j]);
        }

        int answer;
        printf("Your answer (1-4): ");
        scanf("%d", &answer);

        if (answer - 1 == exam->questions[i].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! Correct answer was: %s\n", exam->questions[i].options[exam->questions[i].answer]);
        }
    }

    display_results(score, exam->question_count);
}

void display_results(int score, int total_questions) {
    printf("You scored %d out of %d.\n", score, total_questions);
}