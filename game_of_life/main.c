#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define ROWS 40
#define COLS 40

void print_grid(int grid[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (grid[i][j] == 1) {
        printf("@");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int count_neighbors(int grid[ROWS][COLS], int row, int col) {
  int count = 0;

  for (int di = -1; di <= 1; di++) {
    for (int dj = -1; dj <= 1; dj++) {
      if (di == 0 && dj == 0) {
        continue;
      }

      if (row + di < 0 || row + di >= ROWS || col + dj < 0 ||
          col + dj >= COLS) {
        continue;
      }

      if (grid[row + di][col + dj] == 1) {
        count += 1;
      }
    }
  }

  return count;
}

void next_generation(int grid[ROWS][COLS]) {
  int temp_grid[ROWS][COLS];
  memcpy(temp_grid, grid, sizeof(int) * ROWS * COLS);

  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      bool is_alive = temp_grid[i][j] == 1;
      int neighbors = count_neighbors(temp_grid, i, j);

      if (is_alive && (neighbors == 2 || neighbors == 3)) {
        grid[i][j] = 1;
      } else if (!is_alive && neighbors == 3) {
        grid[i][j] = 1;
      } else {
        grid[i][j] = 0;
      }
    }
  }
}

void load_standard(const char *path, int grid[ROWS][COLS]) {
  FILE *file;
  char line[1024];
  int x = 0;

  file = fopen(path, "r");

  if (file == NULL) {
    fprintf(stderr, "Failed to open file: %s\n", path);
    exit(1);
  }

  while (fgets(line, sizeof(line), file) != NULL && x < ROWS) {
    int y = 0;

    for (int i = 0; line[i] != '\0' && y < COLS; i++) {
      char c = line[i];

      if (c == '\n' || c == '\r') {
        continue;
      }

      if (c == '@') {
        grid[x][y] = 1;
      } else {
        grid[x][y] = 0;
      }

      y++;
    }

    x++;
  }

  fclose(file);
}

int main() {
  int grid[ROWS][COLS] = {0};

  load_standard("gun.txt", grid);

  for (;;) {
    system("clear");
    print_grid(grid);
    next_generation(grid);
    usleep(200000);
  }

  return 0;
}
