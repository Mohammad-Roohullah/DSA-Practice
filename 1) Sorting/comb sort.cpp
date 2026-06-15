#include <iostream>
using namespace std;

void combSort(int arr[], int n) {
    int gap = n;
    bool swapped;

    while (gap > 1 || swapped) {
        gap = max(1, int(gap / 1.3));
        swapped = false;

        for (int i = 0; i < n - gap; i++) {
            if (arr[i] > arr[i + gap]) {
                swap(arr[i], arr[i + gap]);
                swapped = true;
            }
        }
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int main() {
    int arr[] = { 64, 34, 25, 12, 22, 11, 90 };
    int n = sizeof(arr) / sizeof(arr[0]);

    cout << "Before Comb Sort:\n";
    printArray(arr, n);

    combSort(arr, n);

    cout << "\nAfter Comb Sort:\n";
    printArray(arr, n);

    return 0;
}
