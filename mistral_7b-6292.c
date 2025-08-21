//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: Cryptic
#define SITE_NUM 100
#define DRY 0
#define WET 1

typedef struct { int st; } Site;

void site_init(Site* s, int x, int y) { s->st = DRY; }
int site_isfull(Site* s) { return s->st == WET; }
void site_wet(Site* s) { s->st = WET; }
void site_connect(Site* s1, Site* s2) {
  if (s1->st == DRY && s2->st == WET) {
    s1->st = WET;
  }
}

Site grid[SITE_NUM][SITE_NUM];

void init_grid() { int i, j; for (i = 0; i < SITE_NUM; i++)
  for (j = 0; j < SITE_NUM; j++) site_init(&grid[i][j], i, j); }

int in_bounds(int x, int y) { return x >= 0 && x < SITE_NUM && y >= 0 && y < SITE_NUM; }

void drop_water(int x, int y) {
  if (in_bounds(x, y)) {
    site_wet(&grid[x][y]);
    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};
    int i;
    for (i = 0; i < 4; i++) {
      int nx = x + dx[i], ny = y + dy[i];
      if (in_bounds(nx, ny) && site_isfull(&grid[nx][ny])) site_connect(&grid[x][y], &grid[nx][ny]);
    }
  }
}

int main() {
  init_grid();
  int i, j;
  for (i = 0; i < 64; i++) {
    int x = rand() % SITE_NUM, y = rand() % SITE_NUM;
    drop_water(x, y);
  }

  for (i = 0; i < SITE_NUM; i++) {
    for (j = 0; j < SITE_NUM; j++) {
      if (site_isfull(&grid[i][j])) printf("W ");
      else printf("D ");
    }
    printf("\n");
  }

  return 0;
}

// vim: ft=c