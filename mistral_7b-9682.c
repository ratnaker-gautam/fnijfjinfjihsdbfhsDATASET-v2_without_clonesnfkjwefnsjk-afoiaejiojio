//MISTRAL-7B DATASET v1.0 Category: Online Examination System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#define EXAM_FILE "exam.bin"
#define QUESTIONS_FILE "questions.txt"

typedef struct {
    int id;
    char question[256];
    char answer[256];
    char next_question[256];
} Question;

int main() {
    int fd_exam, fd_questions, i, j, len, questions_count;
    Question *questions;
    char buf[1024];

    fd_exam = open(EXAM_FILE, O_RDWR);
    fd_questions = open(QUESTIONS_FILE, O_RDONLY);

    if (fd_exam < 0 || fd_questions < 0) {
        perror("Error opening files");
        exit(1);
    }

    ftruncate(fd_exam, 0);
    questions = mmap(NULL, sizeof(Question) * 10, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd_questions, 0);

    if (questions == MAP_FAILED) {
        perror("Error mapping file to memory");
        close(fd_exam);
        close(fd_questions);
        exit(1);
    }

    fseek(fd_questions, 0, SEEK_END);
    len = read(fd_questions, buf, 1024);
    questions_count = 0;

    while (len > 0) {
        Question q;
        sscanf(buf, "%d%[^\n]\n%s%s", &q.id, q.question, q.answer);
        questions[questions_count++] = q;

        if (feof(fd_questions))
            break;

        fseek(fd_questions, 0, SEEK_SET);
        len = read(fd_questions, buf, 1024);
    }

    close(fd_questions);

    for (i = 0; i < questions_count; i++) {
        Question *q = &questions[i];

        if (i == questions_count - 1) {
            strcpy(q->next_question, "\0");
            continue;
        }

        Question *next = &questions[i + 1];

        strcpy(q->next_question, next->question);
    }

    lseek(fd_exam, 0, SEEK_SET);
    write(fd_exam, (char *)questions, sizeof(Question) * questions_count);

    munmap(questions, sizeof(Question) * questions_count);
    close(fd_exam);

    printf("Exam created successfully!\n");

    for (i = 0; i < questions_count; i++) {
        Question q = questions[i];
        printf("%d. %s\n%s\n", q.id, q.question, q.answer);

        if (i < questions_count - 1) {
            Question next = questions[i + 1];
            printf("Next question: %s\n\n", next.question);
        }
    }

    return 0;
}