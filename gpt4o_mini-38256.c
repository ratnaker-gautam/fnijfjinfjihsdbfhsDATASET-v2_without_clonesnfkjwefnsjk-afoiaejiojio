//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_EXAMS 5
#define MAX_TITLE_LENGTH 50

typedef struct {
    char question[100];
    char options[MAX_OPTIONS][50];
    int correctAnswer; // index of the correct answer
} Question;

typedef struct {
    char title[MAX_TITLE_LENGTH];
    Question questions[MAX_QUESTIONS];
    int questionCount;
} Exam;

typedef struct Shape {
    char name[20];
    double (*area)(struct Shape* shape);
    double (*perimeter)(struct Shape* shape);
    void (*describe)(struct Shape* shape);
} Shape;

double area_circle(Shape* shape) {
    double radius = 5.0; // Static radius for demo purposes
    return 3.14 * radius * radius; // πr²
}

double perimeter_circle(Shape* shape) {
    double radius = 5.0; // Static radius for demo purposes
    return 2 * 3.14 * radius; // 2πr
}

void describe_circle(Shape* shape) {
    printf("This is a %s.\n", shape->name);
}

void init_circle(Shape* shape) {
    strcpy(shape->name, "Circle");
    shape->area = area_circle;
    shape->perimeter = perimeter_circle;
    shape->describe = describe_circle;
}

double area_square(Shape* shape) {
    double side = 4.0; // Static side length for demo purposes
    return side * side; // s²
}

double perimeter_square(Shape* shape) {
    double side = 4.0; // Static side length for demo purposes
    return 4 * side; // 4s
}

void describe_square(Shape* shape) {
    printf("This is a %s.\n", shape->name);
}

void init_square(Shape* shape) {
    strcpy(shape->name, "Square");
    shape->area = area_square;
    shape->perimeter = perimeter_square;
    shape->describe = describe_square;
}

void add_question(Exam* exam) {
    if (exam->questionCount >= MAX_QUESTIONS) {
        printf("Maximum number of questions reached.\n");
        return;
    }

    Question* question = &exam->questions[exam->questionCount];
    printf("Enter question: ");
    getchar(); // To consume the newline
    fgets(question->question, sizeof(question->question), stdin);
    question->question[strcspn(question->question, "\n")] = 0; // Remove newline

    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("Enter option %d: ", i + 1);
        fgets(question->options[i], sizeof(question->options[i]), stdin);
        question->options[i][strcspn(question->options[i], "\n")] = 0; // Remove newline
    }

    printf("Enter the correct answer (1-%d): ", MAX_OPTIONS);
    scanf("%d", &question->correctAnswer);
    exam->questionCount++;
}

void take_exam(Exam* exam) {
    int score = 0;
    printf("Taking Exam: %s\n", exam->title);

    for (int i = 0; i < exam->questionCount; i++) {
        Question* question = &exam->questions[i];
        printf("%s\n", question->question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, question->options[j]);
        }
        int answer;
        printf("Your answer: ");
        scanf("%d", &answer);
        if (answer - 1 == question->correctAnswer) {
            score++;
        }
    }

    printf("You scored %d out of %d.\n", score, exam->questionCount);
}

int main() {
    Exam exams[MAX_EXAMS];
    int examCount = 0;

    // Adding exams
    for (int i = 0; i < 2; i++) {
        printf("Enter exam title: ");
        getchar(); // Consume any leftover newline character
        fgets(exams[i].title, sizeof(exams[i].title), stdin);
        exams[i].title[strcspn(exams[i].title, "\n")] = 0; // Remove newline
        exams[i].questionCount = 0;

        for (int j = 0; j < 2; j++) {
            add_question(&exams[i]);
        }
        examCount++;
    }

    // Taking exams
    for (int i = 0; i < examCount; i++) {
        take_exam(&exams[i]);
    }

    // Demonstrate shape-shifting
    Shape circle, square;
    init_circle(&circle);
    init_square(&square);

    Shape* shapes[2] = { &circle, &square };
    
    for (int i = 0; i < 2; i++) {
        shapes[i]->describe(shapes[i]);
        printf("Area: %.2f\n", shapes[i]->area(shapes[i]));
        printf("Perimeter: %.2f\n\n", shapes[i]->perimeter(shapes[i]));
    }

    return 0;
}