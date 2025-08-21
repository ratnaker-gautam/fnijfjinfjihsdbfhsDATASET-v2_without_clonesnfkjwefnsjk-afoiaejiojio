//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: minimalist
#include <stdio.h>

int main() {
  system("clear");
  printf("   Periodical Table\n");
  printf("------------------------\n");
  printf("Group\tElement\tAtomic No.\tSymbol\tProperties\n");
  printf("------------------------\n");

  for (int i = 1; i <= 18; i++) {
    printf("%d\t", i);
    switch (i) {
      case 1:
        printf("Hydrogen\t1\tH\tGas\n");
        break;
      case 2:
        printf("Helium\t2\tHe\tGas\n");
        break;
      case 3:
        printf("Lithium\t3\tLi\tMetal\n");
        break;
      case 4:
        printf("Sodium\t4\tNa\tMetal\n");
        break;
      case 5:
        printf("Magnesium\t5\tMg\tMetal\n");
        break;
      case 6:
        printf("Aluminium\t13\tAl\tMetal\n");
        break;
      case 7:
        printf("Potassium\t7\tK\tMetal\n");
        break;
      case 8:
        printf("Calcium\t8\tCa\tMetal\n");
        break;
      case 9:
        printf("Scandium\t21\tSc\tTransition Metal\n");
        break;
      case 10:
        printf("Titanium\t22\tTi\tTransition Metal\n");
        break;
      case 11:
        printf("Nickel\t28\tNi\tTransition Metal\n");
        break;
      case 12:
        printf("Cobalt\t27\tCo\tTransition Metal\n");
        break;
      case 13:
        printf("Iron\t26\tFe\tTransition Metal\n");
        break;
      case 14:
        printf("Xenon\t54\tXe\tGas\n");
        break;
      case 15:
        printf("Phosphorus\t15\tP\tNonmetal\n");
        break;
      case 16:
        printf("Sulfur\t16\tS\tNonmetal\n");
        break;
      case 17:
        printf("Chlorine\t17\tCl\tNonmetal\n");
        break;
      case 18:
        printf("Argon\t18\tAr\tGas\n");
        break;
    }
  }

  return 0;
}