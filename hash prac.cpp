#include <iostream>
#include <string>
using namespace std;

class Hashing {
public:
    int* table;
    char* characters;
    int size;

    // Constructor to initialize the hash table
    Hashing() {
        size = 26;
        table = new int[size];
        characters = new char[size];
        for (int i = 0; i < size; i++) {
            table[i] = 0;
            characters[i] = 'a' + i;  // Initialize characters 'a' to 'z'
        }
    }

    // Function to count frequency of each character
    void count_freq(string s) {
        for (int i = 0; i < s.length(); i++) {
            if (s[i] >= 'a' && s[i] <= 'z') {
                table[s[i] - 'a']++;  // Count the frequency of the character
            }
        }
    }

    // Merge Sort function
    void merge(int left, int right) {
        if (left >= right) return;

        int mid = left + (right - left) / 2;

        // Recursively divide and conquer
        merge(left, mid);
        merge(mid + 1, right);

        // Merge the two halves
        mergeArrays(left, mid, right);
    }

    // Merge function to merge two sorted halves
    void mergeArrays(int left, int mid, int right) {
        int n1 = mid - left + 1;
        int n2 = right - mid;

        // Create temporary arrays
        int leftFreq[n1], rightFreq[n2];
        char leftChars[n1], rightChars[n2];

        // Copy data into temporary arrays
        for (int i = 0; i < n1; i++) {
            leftFreq[i] = table[left + i];
            leftChars[i] = characters[left + i];
        }

        for (int i = 0; i < n2; i++) {
            rightFreq[i] = table[mid + 1 + i];
            rightChars[i] = characters[mid + 1 + i];
        }

        // Merge the two halves into the original array
        int i = 0, j = 0, k = left;
        while (i < n1 && j < n2) {
            // Sort by frequency first (descending), then alphabetically (ascending)
            if (leftFreq[i] > rightFreq[j] || (leftFreq[i] == rightFreq[j] && leftChars[i] < rightChars[j])) {
                table[k] = leftFreq[i];
                characters[k] = leftChars[i];
                i++;
            } else {
                table[k] = rightFreq[j];
                characters[k] = rightChars[j];
                j++;
            }
            k++;
        }

        // Copy any remaining elements
        while (i < n1) {
            table[k] = leftFreq[i];
            characters[k] = leftChars[i];
            i++;
            k++;
        }

        while (j < n2) {
            table[k] = rightFreq[j];
            characters[k] = rightChars[j];
            j++;
            k++;
        }
    }

    // Function to display the sorted frequency table
    void displayTable() {
        for (int i = 0; i < size; i++) {
            if (table[i] > 0) {
                cout << characters[i] << ": " << table[i] << endl;
            }
        }
    }
};

int main() {
    Hashing h;
    string s = "hello my name is mohammad roohullah";

    h.count_freq(s);
    h.merge(0, 25);  // Perform Merge Sort on the frequency table
    h.displayTable();  // Display the sorted frequencies

    return 0;
}

