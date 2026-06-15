#include <iostream>
using namespace std;

int partition(int array[], int low, int high){
    int pivot = array[high]; // pivot element
    int i = low - 1; // index of smaller element

    for(int j = low; j < high; j++){
        if(array[j] < pivot){
            i++;
            swap(array[i], array[j]);
        }
    }

    swap(array[i + 1], array[high]);
    return i + 1;
}

void quickSort(int array[], int low, int high){
    if(low < high){
        int pivotIndex = partition(array, low, high);

        quickSort(array, low, pivotIndex - 1);
        quickSort(array, pivotIndex + 1, high);
    }
}

void print(int array[], int size){
    for(int i = 0; i < size; i++){
        cout << array[i] << " ";
    }
    cout << endl;
}

int main(){
    int array[] = { 64, 34, 25, 12, 22, 11, 90 };
    int size = sizeof(array) / sizeof(array[0]);

    cout << "Before Quick Sort:\n";
    print(array, size);

    quickSort(array, 0, size - 1);

    cout << "\nAfter Quick Sort:\n";
    print(array, size);

    return 0;
}
