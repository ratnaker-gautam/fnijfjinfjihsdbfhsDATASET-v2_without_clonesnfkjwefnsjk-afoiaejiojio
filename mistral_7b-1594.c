//MISTRAL-7B DATASET v1.0 Category: Expense Tracker ; Style: optimized
#define MAX_EXPENSES 100
#define MONTHS 12

typedef struct {
    char month[3];
    int year;
    float expenses[MAX_EXPENSES];
    int num_expenses;
} ExpenseTracker;

ExpenseTracker tracker;

void initialize_tracker() {
    strcpy(tracker.month, "Jan");
    tracker.year = 2022;
    tracker.num_expenses = 0;
}

void add_expense(float expense) {
    tracker.expenses[tracker.num_expenses] = expense;
    tracker.num_expenses++;

    if (tracker.num_expenses >= MAX_EXPENSES) {
        printf("Expense tracker is full.\n");
        return;
    }
}

void print_expenses() {
    float total = 0;
    printf("\nExpenses for %s %d:\n", tracker.month, tracker.year);

    for (int i = 0; i < tracker.num_expenses; i++) {
        total += tracker.expenses[i];
        printf("%.2f\n", tracker.expenses[i]);
    }

    printf("Total expenses: %.2f\n", total);
}

void next_month() {
    if (tracker.num_expenses > 0) {
        tracker.num_expenses = 0;

        tracker.year++;

        if (strlen(tracker.month) < 3) {
            int len = strlen(tracker.month);
            tracker.month[len++] = '1';
            tracker.month[len++] = '\0';

            for (int i = 0; i < len - 2; i++) {
                if (tracker.month[i] == ' ') {
                    tracker.month[i] = '0' + (tracker.month[i + 1] - '0' + 1) % 10;
                    break;
                }
            }
        }

        int first_letter = tracker.month[0] - 'A' + 1;

        if (first_letter > 1) {
            strcpy(tracker.month, "Jan");
            tracker.year++;
            first_letter = 0;
        }

        for (int i = 0; i < 3 && tracker.month[i] != '\0'; i++) {
            tracker.month[i] = tracker.month[i] + 1;

            if (tracker.month[i] > 'Z') {
                tracker.month[i] = 'A';

                if (i < 2) {
                    continue;
                }

                next_month();
                return;
            }
        }
    } else {
        initialize_tracker();
    }
}

int main() {
    initialize_tracker();

    add_expense(50.0);
    add_expense(25.50);
    add_expense(10.0);

    print_expenses();

    add_expense(15.50);

    printf("\nExpenses for next month:\n");
    next_month();

    add_expense(75.0);

    print_expenses();

    return 0;
}