//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

#define TASK_POOL_SIZE 10

typedef struct task {
    void (*function)();
    uint64_t delay;
    struct task *next;
} task_t;

typedef struct task_pool {
    task_t *head;
    task_t *tail;
    int size;
} task_pool_t;

void task_pool_init(task_pool_t *pool) {
    pool->head = NULL;
    pool->tail = NULL;
    pool->size = 0;
}

void task_pool_destroy(task_pool_t *pool) {
    task_t *current, *next;
    current = pool->head;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

void task_pool_add(task_pool_t *pool, task_t *task) {
    if (pool->size == TASK_POOL_SIZE) {
        return;
    }
    if (pool->head == NULL) {
        pool->head = task;
        pool->tail = task;
    } else {
        pool->tail->next = task;
        pool->tail = task;
    }
    pool->size++;
}

task_t *task_pool_remove(task_pool_t *pool) {
    if (pool->size == 0) {
        return NULL;
    }
    task_t *task = pool->head;
    pool->head = pool->head->next;
    pool->size--;
    return task;
}

void task_function1() {
    printf("Task 1 executed!\n");
}

void task_function2() {
    printf("Task 2 executed!\n");
}

void task_function3() {
    printf("Task 3 executed!\n");
}

int main() {
    task_pool_t pool;
    task_pool_init(&pool);

    task_t task1 = {
        .function = &task_function1,
        .delay = 1000,
        .next = NULL,
    };
    task_pool_add(&pool, &task1);

    task_t task2 = {
        .function = &task_function2,
        .delay = 2000,
        .next = NULL,
    };
    task_pool_add(&pool, &task2);

    task_t task3 = {
        .function = &task_function3,
        .delay = 3000,
        .next = NULL,
    };
    task_pool_add(&pool, &task3);

    while (pool.size > 0) {
        task_t *task = task_pool_remove(&pool);
        task->function();
    }

    task_pool_destroy(&pool);

    return 0;
}