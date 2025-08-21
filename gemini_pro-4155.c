//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

// Shared data structure to store financial information
typedef struct {
    double income;
    double expenses;
    double savings;
    pthread_mutex_t lock;
} financial_data;

// Thread function to update income
void *update_income(void *arg) {
    financial_data *data = (financial_data *)arg;

    while (1) {
        // Simulate earning income (e.g., from a job)
        double new_income = rand() % 100;

        // Acquire the lock to protect the shared data
        pthread_mutex_lock(&data->lock);

        // Update the income
        data->income += new_income;

        // Release the lock
        pthread_mutex_unlock(&data->lock);

        // Sleep for a random amount of time (simulating time between income events)
        sleep(rand() % 5);
    }

    return NULL;
}

// Thread function to update expenses
void *update_expenses(void *arg) {
    financial_data *data = (financial_data *)arg;

    while (1) {
        // Simulate spending money (e.g., on bills, food, etc.)
        double new_expenses = rand() % 50;

        // Acquire the lock to protect the shared data
        pthread_mutex_lock(&data->lock);

        // Update the expenses
        data->expenses += new_expenses;

        // Release the lock
        pthread_mutex_unlock(&data->lock);

        // Sleep for a random amount of time (simulating time between expense events)
        sleep(rand() % 3);
    }

    return NULL;
}

// Thread function to update savings
void *update_savings(void *arg) {
    financial_data *data = (financial_data *)arg;

    while (1) {
        // Calculate the amount to save (income minus expenses)
        double new_savings = data->income - data->expenses;

        // Acquire the lock to protect the shared data
        pthread_mutex_lock(&data->lock);

        // Update the savings
        data->savings += new_savings;

        // Release the lock
        pthread_mutex_unlock(&data->lock);

        // Sleep for a random amount of time (simulating time between savings events)
        sleep(rand() % 2);
    }

    return NULL;
}

int main() {
    // Initialize the financial data structure
    financial_data data;
    data.income = 0;
    data.expenses = 0;
    data.savings = 0;
    pthread_mutex_init(&data.lock, NULL);

    // Create the threads
    pthread_t income_thread, expenses_thread, savings_thread;
    pthread_create(&income_thread, NULL, update_income, &data);
    pthread_create(&expenses_thread, NULL, update_expenses, &data);
    pthread_create(&savings_thread, NULL, update_savings, &data);

    // Join the threads
    pthread_join(income_thread, NULL);
    pthread_join(expenses_thread, NULL);
    pthread_join(savings_thread, NULL);

    // Print the final financial status
    printf("Income: %.2f\n", data.income);
    printf("Expenses: %.2f\n", data.expenses);
    printf("Savings: %.2f\n", data.savings);

    return 0;
}