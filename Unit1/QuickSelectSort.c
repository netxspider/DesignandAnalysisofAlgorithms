#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void swap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int arr[], int l, int r){
    int p = arr[r];
    int i = l;

    for(int j=l; j<=r-1; j++){
        if(arr[j]<=p){
            swap(&arr[i], &arr[j]);
            i++;
        }
    }
    swap(&arr[i], &arr[r]);
    return i;
}

int quickSelect(int arr[], int l, int r, int k){
    if(k>0 && k<r-l+1){
        int pivot = partition(arr, l, r);

        if(pivot-l == k-1){
            return arr[pivot];
        }

        if(pivot-l > k-1){
            return quickSelect(arr, l, pivot-1, k);
        }

        return quickSelect(arr, pivot+1, r, k-pivot+l-1);
    }

    return INT_MAX;
}

int main(){
    int arr[]={10, 4, 5, 7, 3, 1};
    int n = sizeof(arr)/sizeof(arr[0]);
    int k=2;
    printf("%d", quickSelect(arr, 0, n-1, k));

    return 0;
    
}