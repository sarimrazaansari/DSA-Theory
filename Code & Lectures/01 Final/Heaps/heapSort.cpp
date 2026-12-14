#include <iostream>
using namespace std;


class HeapSort{
    int arr[100];
    int size;

    public:
        HeapSort(){size=0;};

        void insert(int value) {
            arr[size++] = value;
        }

        void heapifyDown(int n, int i){ //i=parent //n=size
            int largest =i;

            int left= 2*i+1;    //parent.left
            int right= 2*i+2;   //parent.right

            //finding largest among childer
            if(left<n && arr[left]>arr[largest]) largest=left;
            if(right<n && arr[right]>arr[largest]) largest=right;
            
            //heapify
            if(largest!=i){
                swap(arr[largest],arr[i]);

                //now remaining sub trees
                heapifyDown(n,largest);
            }

        }

        void sort(){

            //max heap
            for (int i = size/2 -1; i >=0; i--) // size/2->before all parent and after all childs 
            {
                heapifyDown(size,i);
            }

            //heap Sort
            for(int i=size-1 ; i>0; i--){
                swap(arr[0],arr[i]); //swap first and last element

                //now root is wrong so have to heapify
                heapifyDown(i,0); //the problem is at first index

            }
        }

        void display() {
            for (int i = 0; i < size; i++)
                cout << arr[i] << " ";

            cout << endl;
        }
};

int main() {
    HeapSort h;

    h.insert(40);
    h.insert(10);
    h.insert(30);
    h.insert(50);
    h.insert(20);

    cout << "Before Sorting: ";
    h.display();

    h.sort();

    cout << "After Sorting: ";
    h.display();

    return 0;
}