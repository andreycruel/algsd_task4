#include <iostream>
#include <vector>

using namespace std;

void heapify(vector<int>& array, int heapSize, int rootIndex) {
    int current = rootIndex;

    while (true) {
        int largest = current;
        int leftChild = 2 * current + 1;
        int rightChild = 2 * current + 2;

        if (leftChild < heapSize && array[leftChild] > array[largest]) {
            largest = leftChild;
        }
        if (rightChild < heapSize && array[rightChild] > array[largest]) {
            largest = rightChild;
        }
        if (largest == current) {
            break;
        }

        swap(array[current], array[largest]);
        current = largest;
    }
}

void heapSort(vector<int>& array) {
    int size = static_cast<int>(array.size());

    for (int root = size / 2 - 1; root >= 0; --root) {
        heapify(array, size, root);
    }

    for (int last = size - 1; last > 0; --last) {
        swap(array[0], array[last]);
        heapify(array, last, 0);
    }
}

void printArray(const vector<int>& array) {
    for (int value : array) {
        cout << value << ' ';
    }
    cout << '\n';
}

int main() {
    int size;
    cout << "Number of elements: ";
    cin >> size;

    vector<int> array(size);
    cout << "Elements of array:\n";
    for (int i = 0; i < size; ++i) {
        cin >> array[i];
    }

    cout << "original array: ";
    printArray(array);

    heapSort(array);

    cout << "sorted array: ";
    printArray(array);

    return 0;
}
