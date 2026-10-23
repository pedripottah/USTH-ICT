#include <stdio.h>

int main() {
    int input;
    printf("Enter a number: ");
    scanf("%d", &input);

    for (int j=1; j<=input; j++) {
        int count = 0;
        
        for (int i=1; i<=j; i++) {
            if (j % i == 0) {
                count++;
            }
        }

        if (count == 2) {
            printf("%d is a prime number\n", j);
        }
        else {
            printf("%d is not a prime number\n", j);
        }
    }


    return 0;
}