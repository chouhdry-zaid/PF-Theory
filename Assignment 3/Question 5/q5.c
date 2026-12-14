
/*
Programmer: Zaid
Section: BS-AI-1A
Roll No: 26k-0015

Program Details:
Pattern Printing - Question 5.

The pattern contains two sections.
The upper section contains a pointed top and star groups.
The lower section contains another pointed structure
with outer boundaries and inner stars.

N must be an odd positive integer.
The pattern is generated using nested loops and conditions.
*/

#include <stdio.h>

int main()
{
    int n;

    printf("Enter the value of N: ");
    scanf("%d", &n);

    if (n < 3 || n % 2 == 0)
    {
        printf("Please enter an odd number greater than or equal to 3.");
        return 0;
    }

    int rows = 3 * n;
    int cols = 5 * n;

    char pattern[rows][cols];

    // STEP 1: Fill the complete pattern with spaces

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            pattern[i][j] = ' ';
        }
    }

    int mid = cols / 2;

    // STEP 2: Build the upper section

    for (int i = 0; i < n; i++)
    {
        if (i == 0)
        {
            pattern[i][mid] = '*';
        }
        else if (i == 1)
        {
            pattern[i][mid - 1] = '*';
            pattern[i][mid + 1] = '*';
        }
        else if (i == 2)
        {
            for (int j = mid - n / 2; j <= mid - n / 2 + 2; j++)
            {
                pattern[i][j] = '*';
            }

            for (int j = mid + n / 2 - 2; j <= mid + n / 2; j++)
            {
                pattern[i][j] = '*';
            }
        }
        else
        {
            pattern[i][mid - i] = '*';
            pattern[i][mid + i] = '*';
        }
    }

    // Add horizontal stars in the upper section

    for (int j = mid - 2; j <= mid + 1; j++)
    {
        pattern[n - 2][j] = '*';
    }

    // STEP 3: Build the lower section

    for (int i = 0; i < 2 * n - 1; i++)
    {
        int r = n + i;

        if (i == 0)
        {
            pattern[r][mid] = '*';
        }
        else if (i == 1)
        {
            pattern[r][mid - 1] = '*';
            pattern[r][mid + 1] = '*';
        }
        else if (i < n - 1)
        {
            pattern[r][mid - i] = '*';
            pattern[r][mid + i] = '*';
        }
        else if (i == n - 1)
        {
            // Horizontal star groups on both sides

            for (int j = mid - n; j <= mid - n + 2; j++)
            {
                pattern[r][j] = '*';
            }

            for (int j = mid + n - 2; j <= mid + n; j++)
            {
                pattern[r][j] = '*';
            }
        }
        else
        {
            // Draw outer boundaries

            int distance = i - (n - 2);

            pattern[r][mid - n + distance] = '*';
            pattern[r][mid + n - distance] = '*';

            // Add inner stars near the lower part

            if (i >= n + 1)
            {
                pattern[r][mid - 2] = '*';
                pattern[r][mid + 2] = '*';
            }
        }
    }

    // STEP 4: Print the complete pattern

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%c", pattern[i][j]);
        }

        printf("\n");
    }

    return 0;
}
