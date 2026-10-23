#include <stdio.h>

void selection_sort(float array[], long n){
    int i, j, position;
    float temp;
    // One by one move boundary of unsorted subarray
    for (i = 0; i < (n - 1); i++){        // finding minimum element (n-1) times
        
        // Step 1: Find the minimum element in unsorted array
        position = i;                     // set initial smallest position
        for (j = i + 1; j < n; j++){
            if (array[position] > array[j])
                position = j;             // found the smallest position
        }
        
        // Step 2: Swap the found minimum with the first element
        // Only swap if min_idx actually changed to save operations
        if (position != i){
            temp = array[i];
            array[i] = array[position];
            array[position] = temp;
        }
    }
}


int main() {
    float array[] = {64.5, 34.2, 55.1, 12.0, 22.8, 11.9, 91.3};
    long n = sizeof(array) / sizeof(array[0]);
    selection_sort(array, n);

    printf("Sorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%.2f  ", array[i]);
    }
    printf("\n");

    return 0;
}