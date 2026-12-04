#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>

#define RESET  "\033[0m"
#define RED    "\033[1;31m"
#define GREEN  "\033[1;32m"

static int parseMatrixSize(const char *input, int *n);
static int** createMatrix(int n);
static void fillAscendingMatrix(int** matrix, int n);
static void fillDescendingMatrix(int** matrix, int n);
static void fillRandomMatrix(int** matrix, int n);
static void drawMatrix(int** matrix, int n, const char* color);
static void sortSecondaryDiagonal(int** matrix, int n);
static void freeMatrix(int** matrix, int n);

int main(int argc, char* argv[]) {
    srand((unsigned)time(NULL));
    int ascending = 0;
    int descending = 0;
    int random = 0;
    int n = 0;

    if (argc < 2) {
        char input[100];

        printf("Enter the number of rows and columns of matrix: ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Input error\n");
            return 1;
        }

        input[strcspn(input, "\n")] = '\0';

        if (parseMatrixSize(input, &n)) {
            printf("Invalid input\n");
            return 1;
        }
    }
    else if (argc == 2) {
        if (parseMatrixSize(argv[1], &n)) {
            printf("Invalid input\n");
            return 1;
        }
    }
    else {
        for (int i = 1; i < argc; i++) {
            if (strcmp(argv[i], "--ascending") == 0) {
                ascending = 1;
                if (parseMatrixSize(argv[i + 1], &n)) {
                    printf("Invalid matrix size\n");
                    return 1;
                }
            }
            else if (strcmp(argv[i], "--descending") == 0) {
                descending = 1;
                if (parseMatrixSize(argv[i + 1], &n)) {
                    printf("Invalid matrix size\n");
                    return 1;
                }
            }
            else if (strcmp(argv[i], "--random") == 0) {
                random = 1;
                if (parseMatrixSize(argv[i + 1], &n)) {
                    printf("Invalid matrix size\n");
                    return 1;
                }
            }
        }

        if ((ascending + descending + random) != 1) {
            printf("Impossible to run this program with such arguments\n");
            return 1;
        }
    }

    int** matrix = createMatrix(n);
    if (matrix == NULL) {
        printf("Error allocating memory for matrix\n");
        return 1;
    }

    if (ascending) fillAscendingMatrix(matrix, n);
    else if (descending) fillDescendingMatrix(matrix, n);
    else fillRandomMatrix(matrix, n);

    printf("Original matrix:\n");
    drawMatrix(matrix, n, RED);
    printf("\n");
    sortSecondaryDiagonal(matrix, n);
    printf("Sorted matrix:\n");
    drawMatrix(matrix, n, GREEN);
    freeMatrix(matrix, n);

    return 0;
}


int parseMatrixSize(const char *input, int *n) {
    char *end;
    errno = 0;

    long number = strtol(input, &end, 10);

    if (end == input || *end != '\0' && *end != '\n' ||
        errno == ERANGE) {
        return 1;
        }

    *n = (int)number;
    return 0;
}


int** createMatrix(int n) {
    int** matrix = malloc(n * sizeof(int*));
    if (matrix == NULL) {
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        matrix[i] = malloc(n * sizeof(int));
        if (matrix[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(matrix[j]);
            }
            free(matrix);
            return NULL;
        }
    }

    return matrix;
}


void fillAscendingMatrix(int** matrix, int n) {
    int number = 10;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix[i][j] = number++;
        }
    }
}


void fillDescendingMatrix(int** matrix, int n) {
    int number = 99;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix[i][j] = number--;
        }
    }
}


void fillRandomMatrix(int** matrix, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix[i][j] = 10 + rand() % 90;
        }
    }
}


void drawMatrix(int** matrix, int n, const char* color) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (j + i == n - 1) {
                printf("%s%d%s ", color, matrix[i][j], RESET);
            }
            else printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}


void sortSecondaryDiagonal(int** matrix, int n) {
    for (int i = 1; i < n; i++) {
        int key = matrix[i][n - 1 - i];
        int j = 0;
        while (j < i && key > matrix[j][n - 1 - j]) {
            j++;
        }
        for (int k = i; k > j; k--) {
            matrix[k][n - 1 - k] = matrix[k - 1][n - k];
        }
        matrix[j][n - 1 - j] = key;
    }
}


void freeMatrix(int** matrix, int n) {
    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);
}
