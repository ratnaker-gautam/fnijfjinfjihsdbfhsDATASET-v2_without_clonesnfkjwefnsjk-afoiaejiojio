//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int num;
    char op;
} CalcItem;

int calc(CalcItem *items, int n) {
    for (int i = 0; i < n; i++) {
        switch (items[i].op) {
            case '+':
                items[i].num += items[i+1].num;
                break;
            case '-':
                items[i].num -= items[i+1].num;
                break;
            case '*':
                items[i].num *= items[i+1].num;
                break;
            case '/':
                items[i].num /= items[i+1].num;
                break;
            case '^':
                items[i].num = pow(items[i].num, items[i+1].num);
                break;
            default:
                printf("Error: Invalid operation\n");
                return 0;
        }
    }
    return items[0].num;
}

int main() {
    CalcItem items[] = {
        {'1', '+'},
        {'2', '*'},
        {'3', '/'},
        {'4', '^'},
        {'5', '-'},
        {'6', '*'},
        {'7', '/'},
        {'8', '^'},
        {'9', '-'},
        {'0', '*'},
        {'.', '*'},
        {'=', '*'},
        {'\0', '\0'}
    };
    int n = sizeof(items) / sizeof(CalcItem);
    printf("%d\n", calc(items, n));
    return 0;
}