#include <stdio.h>

int main() {
    int A[100][100];
    int n;
    int sum;
    printf("Enter size for n matrix: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("Enter value for A[%d][%d]: ", i, j);
            scanf("%d", &A[i][j]);
            sum += A[i][j];
        }
    }

    printf("\n");
    
    printf("Matrix A:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", A[i][j]);
        }
        printf("\n");
    }

    printf("\n");
    
    printf("Transposed Matrix A:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", A[j][i]);
        }
        printf("\n");
    }

    printf("\n");

    printf("Sum of all elements in the matrix: %d\n", sum);

    return 0;
}