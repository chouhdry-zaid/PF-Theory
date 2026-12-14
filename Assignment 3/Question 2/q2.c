
/*
Programmer: Zaid
Section: BS-AI-1A
Roll No: 26k-0015

Program Details:
3D Fast Fourier Transform (FFT).

The program reads an N x N x N dataset from GRID3D.TXT.
It dynamically allocates memory for real and imaginary values.

First, it performs 2D FFT on every sheet.
Then it transposes the 3D volume.
Finally, it performs 2D FFT on the transposed sheets
and prints the magnitude of the frequency spectrum
at z = 0.

Note: N must be a power of 2 (2, 4, 8, 16, ...).
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846


// FUNCTION 1: Perform 1D FFT
void fft1D(float *real, float *imag, int N)
{
    int i, j, bit;

    // Step 1: Bit reversal
    j = 0;

    for (i = 1; i < N; i++)
    {
        bit = N / 2;

        while (j & bit)
        {
            j = j ^ bit;
            bit = bit / 2;
        }

        j = j ^ bit;

        if (i < j)
        {
            float temp;

            temp = real[i];
            real[i] = real[j];
            real[j] = temp;

            temp = imag[i];
            imag[i] = imag[j];
            imag[j] = temp;
        }
    }

    // Step 2: Perform FFT in stages
    for (int size = 2; size <= N; size = size * 2)
    {
        int half = size / 2;

        float angle = -2.0 * PI / size;

        for (i = 0; i < N; i = i + size)
        {
            for (j = 0; j < half; j++)
            {
                float wr = cos(angle * j);
                float wi = sin(angle * j);

                int even = i + j;
                int odd = even + half;

                float tr = wr * real[odd] - wi * imag[odd];
                float ti = wr * imag[odd] + wi * real[odd];

                float er = real[even];
                float ei = imag[even];

                real[even] = er + tr;
                imag[even] = ei + ti;

                real[odd] = er - tr;
                imag[odd] = ei - ti;
            }
        }
    }
}


// FUNCTION 2: Perform 2D FFT
void fft2D(float **real_sheet, float **imag_sheet, int N)
{
    // First perform FFT on every row
    for (int i = 0; i < N; i++)
    {
        fft1D(real_sheet[i], imag_sheet[i], N);
    }

    // Allocate temporary arrays for columns
    float *tempReal = (float *)malloc(N * sizeof(float));
    float *tempImag = (float *)malloc(N * sizeof(float));

    if (tempReal == NULL || tempImag == NULL)
    {
        printf("Memory allocation failed!\n");
        free(tempReal);
        free(tempImag);
        exit(1);
    }

    // Now perform FFT on every column
    for (int j = 0; j < N; j++)
    {
        // Extract column values
        for (int i = 0; i < N; i++)
        {
            tempReal[i] = real_sheet[i][j];
            tempImag[i] = imag_sheet[i][j];
        }

        // Apply FFT on the column
        fft1D(tempReal, tempImag, N);

        // Put the results back into the sheet
        for (int i = 0; i < N; i++)
        {
            real_sheet[i][j] = tempReal[i];
            imag_sheet[i][j] = tempImag[i];
        }
    }

    free(tempReal);
    free(tempImag);
}


// FUNCTION 3: Check whether N is a power of 2
int checkPower(int N)
{
    if (N < 2)
    {
        return 0;
    }

    while (N % 2 == 0)
    {
        N = N / 2;
    }

    if (N == 1)
    {
        return 1;
    }

    return 0;
}


int main()
{
    FILE *fp;

    int N;

    // Open input file
    fp = fopen("q2input.txt", "r");

    if (fp == NULL)
    {
        printf("Cannot open GRID3D.TXT!\n");
        return 1;
    }

    // Read dimension
    fscanf(fp, "%d", &N);

    if (!checkPower(N))
    {
        printf("N must be a power of 2!\n");
        fclose(fp);
        return 1;
    }


    // STEP 1: Allocate memory for original volume

    float ***real = (float ***)malloc(N * sizeof(float **));
    float ***imag = (float ***)malloc(N * sizeof(float **));

    float **realRows = (float **)malloc(N * N * sizeof(float *));
    float **imagRows = (float **)malloc(N * N * sizeof(float *));

    float *realData = (float *)malloc(N * N * N * sizeof(float));
    float *imagData = (float *)calloc(N * N * N, sizeof(float));


    if (real == NULL || imag == NULL ||
        realRows == NULL || imagRows == NULL ||
        realData == NULL || imagData == NULL)
    {
        printf("Memory allocation failed!\n");
        fclose(fp);
        return 1;
    }


    // Map sheet pointers and row pointers
    for (int z = 0; z < N; z++)
    {
        real[z] = realRows + z * N;
        imag[z] = imagRows + z * N;

        for (int y = 0; y < N; y++)
        {
            real[z][y] = realData + (z * N * N + y * N);
            imag[z][y] = imagData + (z * N * N + y * N);
        }
    }


    // Read N x N x N real values
    for (int z = 0; z < N; z++)
    {
        for (int y = 0; y < N; y++)
        {
            for (int x = 0; x < N; x++)
            {
                if (fscanf(fp, "%f", &real[z][y][x]) != 1)
                {
                    printf("Invalid input data!\n");
                    fclose(fp);
                    return 1;
                }
            }
        }
    }

    fclose(fp);


    // STEP 2: Apply 2D FFT on every original sheet

    printf("\nStage 1: Applying 2D FFT...\n");

    for (int z = 0; z < N; z++)
    {
        fft2D(real[z], imag[z], N);
    }


    // STEP 3: Allocate memory for transposed volume

    float ***transReal = (float ***)malloc(N * sizeof(float **));
    float ***transImag = (float ***)malloc(N * sizeof(float **));

    float **transRealRows = (float **)malloc(N * N * sizeof(float *));
    float **transImagRows = (float **)malloc(N * N * sizeof(float *));

    float *transRealData = (float *)malloc(N * N * N * sizeof(float));
    float *transImagData = (float *)malloc(N * N * N * sizeof(float));


    if (transReal == NULL || transImag == NULL ||
        transRealRows == NULL || transImagRows == NULL ||
        transRealData == NULL || transImagData == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }


    // Map pointers of transposed volume
    for (int z = 0; z < N; z++)
    {
        transReal[z] = transRealRows + z * N;
        transImag[z] = transImagRows + z * N;

        for (int y = 0; y < N; y++)
        {
            transReal[z][y] = transRealData + (z * N * N + y * N);
            transImag[z][y] = transImagData + (z * N * N + y * N);
        }
    }


    // Perform volume transposition
    // Transposed[z][y][x] = Original[x][y][z]

    printf("Stage 2: Transposing 3D volume...\n");

    for (int z = 0; z < N; z++)
    {
        for (int y = 0; y < N; y++)
        {
            for (int x = 0; x < N; x++)
            {
                transReal[z][y][x] = real[x][y][z];
                transImag[z][y][x] = imag[x][y][z];
            }
        }
    }


    // STEP 4: Apply 2D FFT on transposed sheets

    printf("Stage 3: Applying final 2D FFT...\n");

    for (int z = 0; z < N; z++)
    {
        fft2D(transReal[z], transImag[z], N);
    }


    // STEP 5: Print magnitude of frequency spectrum at z = 0

    printf("\nMagnitude of final frequency spectrum (z = 0):\n\n");

    for (int y = 0; y < N; y++)
    {
        for (int x = 0; x < N; x++)
        {
            float magnitude;

            magnitude = sqrt(
                transReal[0][y][x] * transReal[0][y][x] +
                transImag[0][y][x] * transImag[0][y][x]
            );

            printf("%10.3f ", magnitude);
        }

        printf("\n");
    }


    // STEP 6: Free all allocated memory

    free(realData);
    free(imagData);

    free(realRows);
    free(imagRows);

    free(real);
    free(imag);

    free(transRealData);
    free(transImagData);

    free(transRealRows);
    free(transImagRows);

    free(transReal);
    free(transImag);

    printf("\nMemory successfully freed.\n");

    return 0;
}
