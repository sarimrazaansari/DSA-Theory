#include <iostream>
using namespace std;

int quick(int* arr, int low, int high){
    
    int mid=(low+high)/2;
    int pivot=arr[mid];

    int i=low;  int j=high;

    while(i<=j){
        while(arr[i]<pivot) i++;
        while(arr[j]>pivot) j--;

        if(i<=j){
            swap(arr[i],arr[j]);
            i++;    j--;
        }
    }

    return i;

}

void quickSort(int* arr, int low, int high){
    if(low<high){
        int pivotIdx= quick(arr,low,high);

        quickSort(arr,low,pivotIdx-1);
        quickSort(arr,pivotIdx+1,high);
    }
}

int main()
{
    int arr[] = {8, 3, 1, 7, 0, 10, 2};

    int n = 7;

    cout << "Before Sorting: ";

    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    quickSort(arr, 0, n - 1);

    cout << "\nAfter Sorting: ";

    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    return 0;
}