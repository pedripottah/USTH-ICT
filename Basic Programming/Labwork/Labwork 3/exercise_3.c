#include <stdio.h>

int main() {
    double series;
    int n;
    
    printf("Enter a number (n) to calculate the sum of a series: ");
    scanf("%d", &n);

    for (float i = 1; i <= n; i++) {
        series += 1 / i;
    }

    printf("Sum of the series is approximately: %.4lf\n", series);

    return 0;
}