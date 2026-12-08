#include <stdio.h>
#include <stdlib.h>


// solve sudoku using backtracking
#include <stdio.h>


#define UNASSIGNED 0
#define N 9

// Function declarations
int FindUnassignedLocation(int grid[N][N], int* row,
                           int* col);
int isSafe(int grid[N][N], int row, int col, int num);
int SolveSudoku(int grid[N][N]);
void printGrid(int grid[N][N]);
int UsedInRow(int grid[N][N], int row, int num);
int UsedInCol(int grid[N][N], int col, int num);
int UsedInBox(int grid[N][N], int boxStartRow,
              int boxStartCol, int num);

int SolveSudoku(int grid[N][N])
{
    int row, col;

    if (!FindUnassignedLocation(grid, &row, &col))

        return 1;

    for (int num = 1; num <= 9; num++) {

        if (isSafe(grid, row, col, num)) {

            grid[row][col] = num;

            if (SolveSudoku(grid))
                return 1;


            grid[row][col] = UNASSIGNED;
        }
    }


    return 0;
}

int FindUnassignedLocation(int grid[N][N], int* row,
                           int* col)
{
    for (*row = 0; *row < N; (*row)++) {
        for (*col = 0; *col < N; (*col)++) {
            if (grid[*row][*col] == UNASSIGNED) {
                return 1;
            }
        }
    }
    return 0;
}

int UsedInRow(int grid[N][N], int row, int num)
{
    for (int col = 0; col < N; col++) {
        if (grid[row][col] == num) {
            return 1;
        }
    }
    return 0;
}


int UsedInCol(int grid[N][N], int col, int num)
{
    for (int row = 0; row < N; row++) {
        if (grid[row][col] == num) {
            return 1;
        }
    }
    return 0;
}


int UsedInBox(int grid[N][N], int boxStartRow,
              int boxStartCol, int num)
{
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (grid[row + boxStartRow][col + boxStartCol]
                == num) {
                return 1;
            }
        }
    }
    return 0;
}


int isSafe(int grid[N][N], int row, int col, int num)
{

    return !UsedInRow(grid, row, num)
           && !UsedInCol(grid, col, num)
           && !UsedInBox(grid, row - row % 3, col - col % 3,
                         num)
           && grid[row][col] == UNASSIGNED;
}

void printGrid(int grid[N][N])
{
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}


int main()
{
    // 0 means unassigned cells
    int grid[N][N] = { { 5, 3, 0, 0, 7, 0, 0, 0, 0 },
                       { 6, 0, 0, 1, 9, 5, 0, 0, 0 },
                       { 0, 9, 8, 0, 0, 0, 0, 6, 0 },
                       { 8, 0, 0, 0, 6, 0, 0, 0, 3 },
                       { 4, 0, 0, 8, 0, 3, 0, 0, 1 },
                       { 7, 0, 0, 0, 2, 0, 0, 0, 6 },
                       { 0, 6, 0, 0, 0, 0, 2, 8, 0 },
                       { 0, 0, 0, 4, 1, 9, 0, 0, 5 },
                       { 0, 0, 0, 0, 8, 0, 0, 7, 9 } };

    if (SolveSudoku(grid))
        printGrid(grid);
    else
        printf("No solution exists");

    return 0;
}
