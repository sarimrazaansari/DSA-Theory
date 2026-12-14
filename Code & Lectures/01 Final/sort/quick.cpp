#include <iostream>
using namespace std;

int quick(int* arr, int low, int high){
    int pivot=arr[high];

    int i=low-1;

    for (int j =low; j < high; j++)
    {
        if(arr[j]<pivot) swap(arr[j],arr[++i]); //smaller ek side pr | i->index to put | j check every element and then swap if smaller
    }
    
    swap(arr[i+1],arr[high]);   //move pivot to right place

    return i+1;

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