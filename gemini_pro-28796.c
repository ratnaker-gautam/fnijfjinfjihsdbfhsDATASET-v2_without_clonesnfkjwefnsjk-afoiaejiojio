//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: Donald Knuth
/*
 * Warehouse Management System
 *
 * A program to manage a warehouse of goods.
 *
 * Copyright (c) 1999-2023 The Donald E. Knuth Programming Library
 * <http://www.cs.stanford.edu/~knuth>.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * The following constants define the maximum size of the warehouse and the
 * maximum number of goods that can be stored in it.
 */

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_GOODS 1000

/*
 * The following structure defines a single good.
 */

typedef struct good {
  char name[100];
  int quantity;
  double price;
} good;

/*
 * The following structure defines the warehouse.
 */

typedef struct warehouse {
  good goods[MAX_GOODS];
  int num_goods;
} warehouse;

/*
 * The following function creates a new warehouse.
 */

warehouse *create_warehouse() {
  warehouse *w = (warehouse *)malloc(sizeof(warehouse));
  if (w == NULL) {
    fprintf(stderr, "Error: malloc() failed\n");
    exit(EXIT_FAILURE);
  }
  w->num_goods = 0;
  return w;
}

/*
 * The following function destroys a warehouse and frees all of its resources.
 */

void destroy_warehouse(warehouse *w) {
  free(w);
}

/*
 * The following function adds a good to a warehouse.
 */

void add_good(warehouse *w, good g) {
  if (w->num_goods == MAX_GOODS) {
    fprintf(stderr, "Error: warehouse is full\n");
    exit(EXIT_FAILURE);
  }
  w->goods[w->num_goods++] = g;
}

/*
 * The following function removes a good from a warehouse.
 */

void remove_good(warehouse *w, char *name) {
  int i;
  for (i = 0; i < w->num_goods; i++) {
    if (strcmp(w->goods[i].name, name) == 0) {
      w->goods[i] = w->goods[w->num_goods - 1];
      w->num_goods--;
      return;
    }
  }
  fprintf(stderr, "Error: good not found\n");
  exit(EXIT_FAILURE);
}

/*
 * The following function prints the contents of a warehouse.
 */

void print_warehouse(warehouse *w) {
  int i;
  for (i = 0; i < w->num_goods; i++) {
    printf("%s %d %f\n", w->goods[i].name, w->goods[i].quantity, w->goods[i].price);
  }
}

/*
 * The following function is the main function of the program.
 */

int main() {
  warehouse *w = create_warehouse();
  good g;

  g.quantity = 10;
  g.price = 19.99;
  strcpy(g.name, "Apple");
  add_good(w, g);

  g.quantity = 20;
  g.price = 29.99;
  strcpy(g.name, "Orange");
  add_good(w, g);

  g.quantity = 30;
  g.price = 39.99;
  strcpy(g.name, "Banana");
  add_good(w, g);

  print_warehouse(w);

  remove_good(w, "Orange");

  print_warehouse(w);

  destroy_warehouse(w);

  return 0;
}