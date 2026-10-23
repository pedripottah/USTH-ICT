#include <stdio.h>

void bubble_sort(float array[], long n){    
    for (int i = 0 ; i < n - 1; i++) {
        for (int j = 0 ; j < n - i - 1; j++) {
            if (array[j] > array[j+1]){
                float swap = array[j];
                array[j] = array[j+1];
                array[j+1] = swap;
            }
        }
    }
}

int main() {
    float array[] = {5.0, 1.0, 4.0};
    long n = sizeof(array) / sizeof(array[0]); // n = 4
    bubble_sort(array, n);

    printf("Sorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%.2f  ", array[i]);
    }
    printf("\n");

    return 0;
}