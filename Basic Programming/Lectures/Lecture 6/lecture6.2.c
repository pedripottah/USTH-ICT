#include <stdio.h>

int* increase_elements(int arr[], int size) {
    for (int i =0; i < size; i++) {
        arr[i] = arr[i] + 1;
    }
    int* myPtr = arr;
    return myPtr;
}

int main() {
    int B[] = {1,2,3,4,5};
    int *p;
    p = increase_elements(B,5);
    for (int i = 0; i <5; i++) {
        printf(" %d ", *p+i);
    }
    printf(" \n ");

    return 0;
}