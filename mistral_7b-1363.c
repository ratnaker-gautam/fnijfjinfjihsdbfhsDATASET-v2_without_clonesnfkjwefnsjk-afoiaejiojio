//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: surprised
#include <stdio.h>
#include <stdint.h>
#include <limits.h>
#include <stdbool.h>

#define SWAP(type, x, y) do { type t = (x); (x) = (y); (y) = t; } while(0)

typedef struct {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
} SurpriseBox;

typedef enum {
    RED = 0x01,
    GREEN = 0x02,
    BLUE = 0x04,
    YELLOW = RED | GREEN,
    CYAN = GREEN | BLUE,
    MAGENTA = RED | BLUE,
    WHITE = RED | GREEN | BLUE
} Colors;

bool is_power_of_two(uint32_t n) {
    return (n != 0) && ((n & (n - 1)) == 0);
}

void print_colors(Colors color) {
    switch(color) {
        case RED: printf("Red\n"); break;
        case GREEN: printf("Green\n"); break;
        case BLUE: printf("Blue\n"); break;
        case YELLOW: printf("Yellow\n"); break;
        case CYAN: printf("Cyan\n"); break;
        case MAGENTA: printf("Magenta\n"); break;
        case WHITE: printf("White\n"); break;
    }
}

void surprise_box_init(SurpriseBox* box) {
    box->a = 0xDEADBEEF;
    box->b = 0xCAFEBABE;
    box->c = 0xBADCAFE;
    box->d = 0xEFBADCA;
}

void surprise_box_print_colors(SurpriseBox box) {
    SurpriseBox temp = box;

    print_colors((Colors)(box.a & 0x0F));
    SWAP(Colors, box.a, box.b);
    print_colors((Colors)(box.b & 0x0F));
    SWAP(Colors, box.b, box.c);
    print_colors((Colors)(box.c & 0x0F));
    SWAP(Colors, box.c, box.d);
    print_colors((Colors)(box.d & 0x0F));

    if (is_power_of_two(box.a)) {
        printf("Surprise! The first color is a power of two.\n");
    }

    temp = box;
    box.a = box.b;
    box.b = box.c;
    box.c = box.d;
    box.d = temp.a;
}

int main() {
    SurpriseBox box;
    surprise_box_init(&box);
    printf("Initial colors: ");
    print_colors(box.a & 0x0F);
    print_colors(box.b & 0x0F);
    print_colors(box.c & 0x0F);
    print_colors(box.d & 0x0F);

    printf("\nShuffling colors: ");
    surprise_box_print_colors(box);

    return 0;
}