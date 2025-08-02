#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Global variables for the matrices and dimensions
int matrixARows, matrixAColumns, matrixBRows, matrixBColumns;
int** matrixA;
int** matrixB;
int** resultMatrix;

// Struct to pass arguments to the thread function
typedef struct {
    int startRow;
    int endRow;
    int threadId;
} ThreadArgs;

// Function to get matrix input from the user
void getMatrixInput(int*** matrix, int* rows, int* columns, const char* matrixName) {
    printf("----------------------------------------\n");
    printf("Enter the number of rows for %s: ", matrixName);
    scanf("%d", rows);
    printf("Enter the number of columns for %s: ", matrixName);
    scanf("%d", columns);

    if (*rows <= 0 || *columns <= 0) {
        printf("Error: Matrix dimensions must be positive. Exiting.\n");
        exit(1);
    }

    *matrix = (int**)malloc(*rows * sizeof(int*));
    for (int i = 0; i < *rows; i++) {
        (*matrix)[i] = (int*)malloc(*columns * sizeof(int));
    }

    printf("Enter the elements for %s:\n", matrixName);
    for (int i = 0; i < *rows; i++) {
        printf("Enter elements for row %d:\n", i + 1);
        for (int j = 0; j < *columns; j++) {
            printf("Element [%d][%d]: ", i, j);
            scanf("%d", &(*matrix)[i][j]);
        }
    }

    printf("\nYou entered the following %s:\n", matrixName);
    for (int i = 0; i < *rows; i++) {
        for (int j = 0; j < *columns; j++) {
            printf("%d\t", (*matrix)[i][j]);
        }
        printf("\n");
    }
}

// Function that each thread will execute
void* multiplyMatrix(void* arg) {
    ThreadArgs* args = (ThreadArgs*)arg;

    // Print thread properties at the start of execution
    printf("----------------------------------------\n");
    printf("Thread started:\n");
    printf("ID: %lu\n", pthread_self());
    printf("Assigned rows: %d to %d\n", args->startRow, args->endRow - 1);
    printf("----------------------------------------\n");

    for (int i = args->startRow; i < args->endRow; i++) {
        for (int j = 0; j < matrixBColumns; j++) {
            resultMatrix[i][j] = 0;
            for (int k = 0; k < matrixAColumns; k++) {
                resultMatrix[i][j] += matrixA[i][k] * matrixB[k][j];
            }
        }
    }

    // The thread exits
    printf("----------------------------------------\n");
    printf("Thread finished:\n");
    printf("ID: %lu\n", pthread_self());
    printf("----------------------------------------\n");
    pthread_exit(NULL);
}

int main() {
    getMatrixInput(&matrixA, &matrixARows, &matrixAColumns, "Matrix A");
    getMatrixInput(&matrixB, &matrixBRows, &matrixBColumns, "Matrix B");

    if (matrixAColumns != matrixBRows) {
        printf("Error: Columns of Matrix A must equal rows of Matrix B. Exiting.\n");
        exit(1);
    }

    // Allocate memory for the result matrix
    resultMatrix = (int**)malloc(matrixARows * sizeof(int*));
    for (int i = 0; i < matrixARows; i++) {
        resultMatrix[i] = (int*)malloc(matrixBColumns * sizeof(int));
    }

    int numberOfThreads = sysconf(_SC_NPROCESSORS_ONLN); // Get number of available processors
    if (matrixARows < numberOfThreads) {
        numberOfThreads = matrixARows;
    }

    pthread_t threads[numberOfThreads];
    ThreadArgs threadArgs[numberOfThreads];

    int rowsPerThread = matrixARows / numberOfThreads;
    int remainingRows = matrixARows % numberOfThreads;
    int startRow = 0;

    for (int i = 0; i < numberOfThreads; i++) {
        int endRow = startRow + rowsPerThread;
        if (i < remainingRows) {
            endRow++;
        }

        threadArgs[i].startRow = startRow;
        threadArgs[i].endRow = endRow;
        threadArgs[i].threadId = i;

        if (pthread_create(&threads[i], NULL, multiplyMatrix, (void*)&threadArgs[i]) != 0) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }

        startRow = endRow;
    }

    // Wait for all threads to finish
    for (int i = 0; i < numberOfThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nAll threads have completed the calculations.\n");
    printf("Final Result of Matrix A * Matrix B:\n");

    for (int i = 0; i < matrixARows; i++) {
        for (int j = 0; j < matrixBColumns; j++) {
            printf("%d\t", resultMatrix[i][j]);
        }
        printf("\n");
    }

    // Free all allocated memory
    for (int i = 0; i < matrixARows; i++) free(matrixA[i]);
    free(matrixA);
    for (int i = 0; i < matrixBRows; i++) free(matrixB[i]);
    free(matrixB);
    for (int i = 0; i < matrixARows; i++) free(resultMatrix[i]);
    free(resultMatrix);

    return 0;
}