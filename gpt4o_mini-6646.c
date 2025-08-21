//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPANIES 10
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float current_price;
    float previous_price;
} Company;

Company companies[MAX_COMPANIES];
int num_companies = 0;

void initialize_companies() {
    strcpy(companies[0].name, "TechCorp");
    strcpy(companies[1].name, "HealthInc");
    strcpy(companies[2].name, "FinanceLtd");
    strcpy(companies[3].name, "AgriGrow");
    strcpy(companies[4].name, "EnergiSys");
    strcpy(companies[5].name, "SpaceVoyage");
    strcpy(companies[6].name, "CivicTech");
    strcpy(companies[7].name, "RetailGiant");
    strcpy(companies[8].name, "Foodies");
    strcpy(companies[9].name, "AutoMotive");
    
    num_companies = 10;
    
    for (int i = 0; i < num_companies; i++) {
        companies[i].previous_price = (float)(rand() % 1000) / 10; // randomly set previous price
        companies[i].current_price = companies[i].previous_price; // start equal
    }
}

void update_prices() {
    for (int i = 0; i < num_companies; i++) {
        companies[i].previous_price = companies[i].current_price; // update previous price
        float change = ((float)(rand() % 200) - 100) / 10.0; // up to +/- 10
        companies[i].current_price += change; // apply change
        if (companies[i].current_price < 0) {
            companies[i].current_price = 0; // make sure price doesn't go negative
        }
    }
}

void display_prices() {
    printf("\n--- Stock Market Tracker ---\n");
    for (int i = 0; i < num_companies; i++) {
        printf("%s: %.2f (Previous: %.2f)\n", companies[i].name, companies[i].current_price, companies[i].previous_price);
    }
    printf("-----------------------------\n");
}

void monitor_market() {
    char command[10];
    while (1) {
        update_prices();
        display_prices();

        printf("Enter 'exit' to quit or press Enter to continue: ");
        fgets(command, sizeof(command), stdin);
        
        if (strcmp(command, "exit\n") == 0) {
            break;
        } else if (strlen(command) > 1) {
            printf("Invalid command!\n");
        }
    }
}

typedef struct {
    int year;
    int month;
    int day;
} Date;

void log_activity(const char *activity) {
    FILE *file = fopen("market_log.txt", "a+");
    if (file == NULL) {
        fprintf(stderr, "Could not open log file.\n");
        exit(1);
    }
    
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    
    fprintf(file, "[%02d/%02d/%04d] %s\n", tm->tm_mday, tm->tm_mon + 1, tm->tm_year + 1900, activity);
    fclose(file);
}

void paranoid_mode() {
    char security_check[256];
    printf("Enter security password to activate paranoid mode: ");
    fgets(security_check, sizeof(security_check), stdin);
    
    if (strcmp(security_check, "safe_pass\n") == 0) {
        printf("Paranoid mode activated! All transactions are logged.\n");
        while (1) {
            update_prices();
            display_prices();
            log_activity("Market prices updated.");

            printf("Enter 'exit' to quit or press Enter to continue: ");
            fgets(security_check, sizeof(security_check), stdin);
            if (strcmp(security_check, "exit\n") == 0) {
                break;
            }
        }
    } else {
        printf("Access denied! You are not authorized.\n");
    }
}

int main() {
    srand((unsigned)time(NULL));
    initialize_companies();
    
    int choice;
    printf("Welcome to the Stock Market Tracker\n");
    while (1) {
        printf("1. Monitor Market\n");
        printf("2. Activate Paranoid Mode\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clearing the buffer
        
        switch (choice) {
            case 1:
                monitor_market();
                break;
            case 2:
                paranoid_mode();
                break;
            case 3:
                printf("Exiting the Stock Market Tracker. Stay safe!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}