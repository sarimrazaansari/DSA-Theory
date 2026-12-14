#include <iostream>
using namespace std;

void merge(int *arr, int low, int mid, int high){
    int i=low;
    int j=mid+1;
    
    int temp[100]; int k=0;

    while(i<=mid && j<=high){
        if(arr[i]<arr[j]) temp[k++]=arr[i++];
        if(arr[j]<arr[i]) temp[k++]=arr[j++];
    }

    while(i<=mid) temp[k++]=arr[i++];
    while(j<=high) temp[k++]=arr[j++];

    for (int i = low, k=0; i <= high; i++, k++)
    {
        arr[i]=temp[k];
    }
    

}

void mergeSort(int* arr, int low,int high){
    if (low<high)
    {
        int mid=(low+high)/2;

        mergeSort(arr,low,mid);
        mergeSort(arr,mid+1,high);

        merge(arr,low,mid,high);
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

    mergeSort(arr, 0, n - 1);

    cout << "\nAfter Sorting: ";

    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    return 0;
}