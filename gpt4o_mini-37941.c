//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50
#define TICKER_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char ticker[TICKER_LEN];
    double price;
    int quantity;
} Stock;

void add_stock(Stock *portfolio, int *count);
void display_portfolio(const Stock *portfolio, int count);
void update_stock(Stock *portfolio, int count);
void save_portfolio(const Stock *portfolio, int count);
void load_portfolio(Stock *portfolio, int *count);
void calculate_total_value(const Stock *portfolio, int count);

int main() {
    Stock portfolio[MAX_STOCKS];
    int stock_count = 0;
    int choice;

    load_portfolio(portfolio, &stock_count);

    while (1) {
        printf("\nWelcome to the Stock Market Tracker\n");
        printf("1. Add Stock\n");
        printf("2. Display Portfolio\n");
        printf("3. Update Stock Price\n");
        printf("4. Calculate Total Portfolio Value\n");
        printf("5. Save Portfolio\n");
        printf("6. Load Portfolio\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline character from input buffer

        switch (choice) {
            case 1:
                add_stock(portfolio, &stock_count);
                break;
            case 2:
                display_portfolio(portfolio, stock_count);
                break;
            case 3:
                update_stock(portfolio, stock_count);
                break;
            case 4:
                calculate_total_value(portfolio, stock_count);
                break;
            case 5:
                save_portfolio(portfolio, stock_count);
                break;
            case 6:
                load_portfolio(portfolio, &stock_count);
                break;
            case 7:
                printf("Exiting the program...\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    return 0;
}

void add_stock(Stock *portfolio, int *count) {
    if (*count >= MAX_STOCKS) {
        printf("Portfolio full, cannot add more stocks.\n");
        return;
    }

    printf("Enter stock name: ");
    fgets(portfolio[*count].name, MAX_NAME_LEN, stdin);
    portfolio[*count].name[strcspn(portfolio[*count].name, "\n")] = 0; // Remove newline

    printf("Enter stock ticker: ");
    fgets(portfolio[*count].ticker, TICKER_LEN, stdin);
    portfolio[*count].ticker[strcspn(portfolio[*count].ticker, "\n")] = 0; // Remove newline

    printf("Enter number of shares: ");
    scanf("%d", &portfolio[*count].quantity);
    printf("Enter stock price: ");
    scanf("%lf", &portfolio[*count].price);
    getchar(); // Clear newline character from input buffer

    (*count)++;
}

void display_portfolio(const Stock *portfolio, int count) {
    if (count == 0) {
        printf("Your portfolio is empty.\n");
        return;
    }

    printf("\nYour Portfolio:\n");
    printf("%-15s %-10s %-10s %-10s\n", "Stock Name", "Ticker", "Shares", "Price");
    for (int i = 0; i < count; i++) {
        printf("%-15s %-10s %-10d %-10.2f\n", portfolio[i].name, portfolio[i].ticker, portfolio[i].quantity, portfolio[i].price);
    }
}

void update_stock(Stock *portfolio, int count) {
    char ticker[TICKER_LEN];
    printf("Enter the ticker of the stock to update: ");
    fgets(ticker, TICKER_LEN, stdin);
    ticker[strcspn(ticker, "\n")] = 0; // Remove newline

    for (int i = 0; i < count; i++) {
        if (strcmp(portfolio[i].ticker, ticker) == 0) {
            printf("Enter new price for %s: ", portfolio[i].name);
            scanf("%lf", &portfolio[i].price);
            getchar(); // Clear newline character from input buffer
            return;
        }
    }
    printf("Stock with ticker %s not found in portfolio.\n", ticker);
}

void calculate_total_value(const Stock *portfolio, int count) {
    double total_value = 0.0;
    for (int i = 0; i < count; i++) {
        total_value += portfolio[i].price * portfolio[i].quantity;
    }
    printf("Total Portfolio Value: $%.2f\n", total_value);
}

void save_portfolio(const Stock *portfolio, int count) {
    FILE *file = fopen("portfolio.txt", "w");
    if (!file) {
        printf("Error saving portfolio.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%d,%.2f\n", portfolio[i].name, portfolio[i].ticker, portfolio[i].quantity, portfolio[i].price);
    }

    fclose(file);
    printf("Portfolio saved successfully.\n");
}

void load_portfolio(Stock *portfolio, int *count) {
    FILE *file = fopen("portfolio.txt", "r");
    if (!file) {
        printf("No previous portfolio found. Starting fresh.\n");
        return;
    }

    while (fscanf(file, "%49[^,],%9[^,],%d,%lf\n", portfolio[*count].name, portfolio[*count].ticker, &portfolio[*count].quantity, &portfolio[*count].price) == 4) {
        (*count)++;
    }

    fclose(file);
    printf("Portfolio loaded successfully with %d stocks.\n", *count);
}