#include <stdio.h>

int main() {
    int input;
    int sum = 1;

    printf("Enter an integer: ");
    scanf("%d", &input);

    for (int i = 0; i < input; i++) {
        sum *= input-i;
    }
 
    printf("Factorial of %d is %d\n", input, sum);
    
    return 0;
}