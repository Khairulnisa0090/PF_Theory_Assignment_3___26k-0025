/*Name: Khairulnisa
Roll#: 26K-0025
Section: BAI_1A
Course: Programming Fundamentals
Question1: Conways Game Of Life*/


#include <stdio.h>
#include <stdlib.h>

int **allocateGrid(int n){
    int **grid;
    int i;
   grid = (int **)malloc(n * sizeof(int *));
    if (grid == NULL)
        return NULL;
    for (i = 0; i < n; i++){
        grid[i] = (int *)malloc(n * sizeof(int));
        if (grid[i] == NULL){
            while (i > 0){
                i--;
                free(grid[i]);
            }

            free(grid);
            return NULL;
        }
    }

    return grid;
}

void freeGrid(int **grid, int n)
{
    int i;

    for (i = 0; i < n; i++)
        free(grid[i]);

    free(grid);
}

int countNeighbors(int **grid, int n, int r, int c)
{
    int i, j, count = 0;
    int x, y;

    for (i = -1; i <= 1; i++)
    {
        for (j = -1; j <= 1; j++)
        {
            if (i == 0 && j == 0)
                continue;

            x = r + i;
            y = c + j;

            if (x >= 0 && x < n && y >= 0 && y < n)
            {
                count = count + grid[x][y];
            }
        }
    }
    return count;
}

int main()
{
    int n, generations;
    int i, j, g, neighbors;
    int **curr_grid, **next_grid, **temp;

    printf("Enter grid size: ");
    scanf("%d", &n);
	    if (n <= 0)
    {
        printf("Invalid grid size!");
        return 1;
    }
    printf("Enter number of generations: ");
    scanf("%d", &generations);
   if (generations < 0)
    {
        printf("Invalid generations!");
        return 1;
    }
   curr_grid = allocateGrid(n);
    next_grid = allocateGrid(n);
   if (curr_grid == NULL || next_grid == NULL){
        printf("Memory allocation failed!");
       if (curr_grid != NULL)
            freeGrid(curr_grid, n);
       if (next_grid != NULL)
            freeGrid(next_grid, n);
        return 1;
    }
   printf("Enter grid values (0 or 1):\n");
   for (i = 0; i < n; i++){
        for (j = 0; j < n; j++){
            scanf("%d", &curr_grid[i][j]);
		 if (curr_grid[i][j] != 0 &&
                curr_grid[i][j] != 1){
                printf("Invalid grid value!");
                freeGrid(curr_grid, n);
                freeGrid(next_grid, n);
               return 1;
            }
        }
    }
		for (g = 0; g < generations; g++){
        for (i = 0; i < n; i++){
            for (j = 0; j < n; j++){
                neighbors = countNeighbors(curr_grid, n, i, j);
				                if (curr_grid[i][j] == 1){
                    if (neighbors == 2 || neighbors == 3)
                        next_grid[i][j] = 1;
                    else
                        next_grid[i][j] = 0;
                }
                else {
                    if (neighbors == 3)
                        next_grid[i][j] = 1;
                    else
                        next_grid[i][j] = 0;
                }
            }
        }
		temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;
   }
    printf("\nFinal Grid:\n");
    for (i = 0; i < n; i++){
		 for (j = 0; j < n; j++){
            printf("%d ", curr_grid[i][j]);
        }

        printf("\n");
    }
	freeGrid(curr_grid, n);
    freeGrid(next_grid, n);
	return 0;
}

