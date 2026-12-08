
#include <stdio.h>

#define UNASSIGNED 0
#define N 9

// Function declarations
int FindUnassignedLocation(int grid[N][N], int* row, int* col);
int isSafe(int grid[N][N], int row, int col, int num);
int SolveSudoku(int grid[N][N]);
int UsedInRow(int grid[N][N], int row, int num);
int UsedInCol(int grid[N][N], int col, int num);
int UsedInBox(int grid[N][N], int boxStartRow,
              int boxStartCol, int num);
int isValidBoard(int grid[N][N]);

// Backtracking algorithm
int SolveSudoku(int grid[N][N])
{
    int row, col;

    if (!FindUnassignedLocation(grid, &row, &col))
        return 1;

    for (int num = 1; num <= 9; num++)
    {
        if (isSafe(grid, row, col, num))
        {
            grid[row][col] = num;

            if (SolveSudoku(grid))
                return 1;

            grid[row][col] = UNASSIGNED;
        }
    }

    return 0;
}

int FindUnassignedLocation(int grid[N][N], int* row, int* col)
{
    for (*row = 0; *row < N; (*row)++)
    {
        for (*col = 0; *col < N; (*col)++)
        {
            if (grid[*row][*col] == UNASSIGNED)
                return 1;
        }
    }

    return 0;
}

int UsedInRow(int grid[N][N], int row, int num)
{
    for (int col = 0; col < N; col++)
    {
        if (grid[row][col] == num)
            return 1;
    }

    return 0;
}

int UsedInCol(int grid[N][N], int col, int num)
{
    for (int row = 0; row < N; row++)
    {
        if (grid[row][col] == num)
            return 1;
    }

    return 0;
}

int UsedInBox(int grid[N][N], int boxStartRow,
              int boxStartCol, int num)
{
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (grid[row + boxStartRow][col + boxStartCol] == num)
                return 1;
        }
    }

    return 0;
}

int isSafe(int grid[N][N], int row, int col, int num)
{
    return !UsedInRow(grid, row, num)
        && !UsedInCol(grid, col, num)
        && !UsedInBox(grid, row - row % 3, col - col % 3, num)
        && grid[row][col] == UNASSIGNED;
}

// Check whether the original puzzle has duplicate numbers
int isValidBoard(int grid[N][N])
{
    for (int row = 0; row < N; row++)
    {
        for (int col = 0; col < N; col++)
        {
            int num = grid[row][col];

            if (num < 0 || num > 9)
                return 0;

            if (num != UNASSIGNED)
            {
                grid[row][col] = UNASSIGNED;

                int safe = isSafe(grid, row, col, num);

                grid[row][col] = num;

                if (!safe)
                    return 0;
            }
        }
    }

    return 1;
}

// MAIN: receives input from Python and returns the solution
int main()
{
    int grid[N][N];

    // Read 81 numbers from Python
    for (int row = 0; row < N; row++)
    {
        for (int col = 0; col < N; col++)
        {
            if (scanf("%d", &grid[row][col]) != 1)
            {
                printf("0\n");
                return 0;
            }
        }
    }

    // Validate the input puzzle
    if (!isValidBoard(grid))
    {
        printf("0\n");
        return 0;
    }

    // Solve the puzzle
    if (SolveSudoku(grid))
    {
        printf("1\n");

        // Return the solved grid
        for (int row = 0; row < N; row++)
        {
            for (int col = 0; col < N; col++)
            {
                printf("%d ", grid[row][col]);
            }
            printf("\n");
        }
    }
    else
    {
        printf("0\n");
    }

    return 0;
}

