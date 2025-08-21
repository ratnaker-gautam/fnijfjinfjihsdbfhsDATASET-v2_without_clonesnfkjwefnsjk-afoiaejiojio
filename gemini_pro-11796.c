//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

#define MAX_STUDENTS 10
#define MAX_QUESTIONS 10
#define MAX_ANSWER_LENGTH 100

struct student {
    int id;
    char name[50];
    char answers[MAX_QUESTIONS][MAX_ANSWER_LENGTH];
};

struct instructor {
    int id;
    char name[50];
    char questions[MAX_QUESTIONS][MAX_ANSWER_LENGTH];
};

struct message {
    long mtype;
    union {
        struct student student;
        struct instructor instructor;
    } data;
};

int main() {
    // Create a message queue for communication between the instructor and students.
    int msgqid = msgget(IPC_PRIVATE, IPC_CREAT | 0600);
    if (msgqid == -1) {
        perror("msgget");
        exit(1);
    }

    // Create a shared memory segment for storing the students' answers.
    int shmid = shmget(IPC_PRIVATE, sizeof(struct student) * MAX_STUDENTS, IPC_CREAT | 0600);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    // Attach the shared memory segment to the process's address space.
    struct student *students = (struct student *)shmat(shmid, NULL, 0);
    if (students == (struct student *)-1) {
        perror("shmat");
        exit(1);
    }

    // Create a child process to act as the instructor.
    int pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        // Instructor process.

        // Initialize the instructor's data.
        struct instructor instructor;
        instructor.id = 1;
        strcpy(instructor.name, "Mr. Smith");
        for (int i = 0; i < MAX_QUESTIONS; i++) {
            sprintf(instructor.questions[i], "Question %d", i + 1);
        }

        // Send the questions to the students.
        for (int i = 0; i < MAX_STUDENTS; i++) {
            struct message message;
            message.mtype = 1;
            message.data.instructor = instructor;
            if (msgsnd(msgqid, &message, sizeof(message.data.instructor), 0) == -1) {
                perror("msgsnd");
                exit(1);
            }
        }

        // Receive the students' answers.
        for (int i = 0; i < MAX_STUDENTS; i++) {
            struct message message;
            if (msgrcv(msgqid, &message, sizeof(message.data.student), 2, 0) == -1) {
                perror("msgrcv");
                exit(1);
            }
            students[i] = message.data.student;
        }

        // Grade the students' answers.
        for (int i = 0; i < MAX_STUDENTS; i++) {
            int score = 0;
            for (int j = 0; j < MAX_QUESTIONS; j++) {
                if (strcmp(students[i].answers[j], instructor.questions[j]) == 0) {
                    score++;
                }
            }
            printf("Student %d: %s, Score: %d\n", students[i].id, students[i].name, score);
        }

        // Detach the shared memory segment from the process's address space.
        if (shmdt(students) == -1) {
            perror("shmdt");
            exit(1);
        }

        // Exit the child process.
        exit(0);
    } else {
        // Student process.

        // Initialize the student's data.
        struct student student;
        student.id = 1;
        strcpy(student.name, "John Doe");
        for (int i = 0; i < MAX_QUESTIONS; i++) {
            strcpy(student.answers[i], "Answer");
        }

        // Receive the questions from the instructor.
        struct message message;
        if (msgrcv(msgqid, &message, sizeof(message.data.instructor), 1, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }
        struct instructor instructor = message.data.instructor;

        // Answer the questions.
        for (int i = 0; i < MAX_QUESTIONS; i++) {
            printf("Question %d: %s\n", i + 1, instructor.questions[i]);
            scanf("%s", student.answers[i]);
        }

        // Send the answers to the instructor.
        message.mtype = 2;
        message.data.student = student;
        if (msgsnd(msgqid, &message, sizeof(message.data.student), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }

        // Detach the shared memory segment from the process's address space.
        if (shmdt(students) == -1) {
            perror("shmdt");
            exit(1);
        }

        // Exit the child process.
        exit(0);
    }

    // Detach the shared memory segment from the process's address space.
    if (shmdt(students) == -1) {
        perror("shmdt");
        exit(1);
    }

    // Remove the shared memory segment.
    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl");
        exit(1);
    }

    // Remove the message queue.
    if (msgctl(msgqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}