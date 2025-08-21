//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_SYMBOLS 100
#define MAX_DATA_POINTS 1000

struct symbol {
    char name[20];
    char ticker[10];
    double price;
};

struct data_point {
    time_t timestamp;
    struct symbol symbol;
};

struct data_series {
    int num_data_points;
    struct data_point data[MAX_DATA_POINTS];
};

void read_data(FILE *fp, struct data_series *series) {
    int i = 0;
    while (fscanf(fp, "%s %s %lf\n", series->data[i].symbol.name, series->data[i].symbol.ticker, &series->data[i].symbol.price) == 3) {
        series->data[i].timestamp = time(NULL);
        i++;
        if (i >= MAX_DATA_POINTS) {
            break;
        }
    }
    series->num_data_points = i;
}

void print_data(struct data_series *series) {
    int i;
    for (i = 0; i < series->num_data_points; i++) {
        printf("%s %s $%.2f\n", series->data[i].symbol.name, series->data[i].symbol.ticker, series->data[i].symbol.price);
    }
}

int main() {
    struct data_series series;
    char filename[50];
    int choice;
    do {
        printf("Enter filename: ");
        scanf("%s", filename);
        FILE *fp = fopen(filename, "r");
        if (fp == NULL) {
            printf("Error opening file.\n");
        } else {
            read_data(fp, &series);
            fclose(fp);
        }
        printf("1. Print data\n");
        printf("2. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                print_data(&series);
                break;
            case 2:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (1);
    return 0;
}