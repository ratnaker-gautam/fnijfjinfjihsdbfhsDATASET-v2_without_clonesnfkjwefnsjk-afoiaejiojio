//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_STUDENTS 10
#define MAX_QUESTIONS 5

pthread_mutex_t lock;
int currentQuestion = 0;

char *questions[MAX_QUESTIONS] = {
    "1. What is the capital of France?\n a) Berlin\n b) Paris\n c) Madrid\n",
    "2. Which planet is known as the Red Planet?\n a) Earth\n b) Mars\n c) Jupiter\n",
    "3. Who wrote 'To Kill a Mockingbird'?\n a) Harper Lee\n b) Mark Twain\n c) Ernest Hemingway\n",
    "4. What is the largest mammal in the world?\n a) Elephant\n b) Blue Whale\n c) Giraffe\n",
    "5. What is the boiling point of water?\n a) 100°C\n b) 90°C\n c) 80°C\n"
};

char *answers[MAX_QUESTIONS] = { "b", "b", "a", "b", "a" };

typedef struct {
    int studentId;
    char responses[MAX_QUESTIONS][2];
} Student;

void *takeExam(void *arg) {
    Student *student = (Student *)arg;
    printf("Student %d started the exam.\n", student->studentId);

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        pthread_mutex_lock(&lock);
        
        if (currentQuestion < MAX_QUESTIONS) {
            printf("Student %d answering question %d:\n%s", 
                student->studentId, currentQuestion + 1, questions[currentQuestion]);
            // Simulate student input
            sprintf(student->responses[currentQuestion], "%c", 'a' + rand() % 3);
            printf("Student %d answered: %s\n", student->studentId, student->responses[currentQuestion]);
            currentQuestion++;
        }
        
        pthread_mutex_unlock(&lock);
        sleep(1); // Simulate time taken to answer
    }

    printf("Student %d finished the exam.\n", student->studentId);
    return NULL;
}

int main() {
    pthread_t threads[MAX_STUDENTS];
    Student students[MAX_STUDENTS];
    
    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < MAX_STUDENTS; i++) {
        students[i].studentId = i + 1;
        memset(students[i].responses, 0, sizeof(students[i].responses));
        pthread_create(&threads[i], NULL, takeExam, (void *)&students[i]);
    }

    for (int i = 0; i < MAX_STUDENTS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nExam Results:\n");
    for (int i = 0; i < MAX_STUDENTS; i++) {
        printf("Student %d Responses: ", students[i].studentId);
        for (int j = 0; j < MAX_QUESTIONS; j++) {
            printf("%s ", students[i].responses[j]);
        }
        printf("\n");
    }

    pthread_mutex_destroy(&lock);
    return 0;
}