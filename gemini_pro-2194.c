//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

// Canvas for the financial masterpiece
struct canvas {
    float income;
    float expenses;
    float savings;
    float debt;
    float net_worth;
};

// Palette of colors for financial artistry
#define INCOME_COLOR "\033[32m"
#define EXPENSE_COLOR "\033[31m"
#define SAVINGS_COLOR "\033[33m"
#define DEBT_COLOR "\033[35m"
#define NET_WORTH_COLOR "\033[36m"

// Brush strokes to paint the canvas
void add_income(struct canvas *canvas, float amount) {
    canvas->income += amount;
}

void add_expense(struct canvas *canvas, float amount) {
    canvas->expenses += amount;
}

void add_savings(struct canvas *canvas, float amount) {
    canvas->savings += amount;
}

void add_debt(struct canvas *canvas, float amount) {
    canvas->debt += amount;
}

// Masterpiece unveiling: Calculate the financial health
void calculate_net_worth(struct canvas *canvas) {
    canvas->net_worth = canvas->income - canvas->expenses + canvas->savings - canvas->debt;
}

// Display the financial masterpiece
void show_canvas(struct canvas *canvas) {
    printf("=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=\n");
    printf("=+=+=+=+=+=+=+=+= Financial Canvas +=+=+=+=+=+=+=+=\n");
    printf("=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=\n\n");

    printf(INCOME_COLOR "Income:\t\t$%.2f\n", canvas->income);
    printf(EXPENSE_COLOR "Expenses:\t\t$%.2f\n", canvas->expenses);
    printf(SAVINGS_COLOR "Savings:\t\t$%.2f\n", canvas->savings);
    printf(DEBT_COLOR "Debt:\t\t\t$%.2f\n", canvas->debt);
    printf(NET_WORTH_COLOR "Net Worth:\t\t$%.2f\n", canvas->net_worth);
}

int main() {
    // Sketch the initial canvas
    struct canvas canvas = {0, 0, 0, 0, 0};

    // Apply paint strokes (transactions)
    add_income(&canvas, 3000);
    add_expense(&canvas, 1500);
    add_savings(&canvas, 500);
    add_debt(&canvas, 1000);

    // Reveal the masterpiece (calculate net worth)
    calculate_net_worth(&canvas);

    // Display the financial masterpiece
    show_canvas(&canvas);

    return 0;
}