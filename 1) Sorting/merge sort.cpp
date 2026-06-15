#include <iostream>
using namespace std;

void merge(int array[], int leftIndex, int middleIndex, int rightIndex){
    int i, j, k;
    int leftSubarraySize = middleIndex - leftIndex + 1;
    int rightSubarraySize = rightIndex - middleIndex;

    int leftSubarray[leftSubarraySize], rightSubarray[rightSubarraySize];

    for(i = 0; i < leftSubarraySize; i++){
        leftSubarray[i] = array[leftIndex + i];
    }

    for(j = 0; j < rightSubarraySize; j++){
        rightSubarray[j] = array[middleIndex + 1 + j];
    }

    i = 0;
    j = 0;
    k = leftIndex;
    while (i < leftSubarraySize && j < rightSubarraySize){
        if(leftSubarray[i] <= rightSubarray[j]){
            array[k] = leftSubarray[i];
            i++;
        } 
		else{
            array[k] = rightSubarray[j];
            j++;
        }
        k++;
    }

    while(i < leftSubarraySize){
        array[k] = leftSubarray[i];
        i++;
        k++;
    }

    while(j < rightSubarraySize){
        array[k] = rightSubarray[j];
        j++;
        k++;
    }
}

void mergeSort(int array[], int leftIndex, int rightIndex){
    if(leftIndex < rightIndex){
        int middleIndex = leftIndex + (rightIndex - leftIndex) / 2;

        mergeSort(array, leftIndex, middleIndex);
        mergeSort(array, middleIndex + 1, rightIndex);

        merge(array, leftIndex, middleIndex, rightIndex);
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

    cout << "Before Merge Sort:\n";
    print(array, size);

    mergeSort(array, 0, size - 1);

    cout << "\nAfter Merge Sort:\n";
    print(array, size);

    return 0;
}
