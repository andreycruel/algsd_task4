#include <chrono>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

using namespace std;

const int NUMBER_OF_RUNS = 3;

struct RunResult {
    double milliseconds;
    bool sorted;
};

int readInt(const string& message, int minimum, int maximum) {
    int value;

    while (true) {
        cout << message;
        if (cin >> value && value >= minimum && value <= maximum) {
            return value;
        }

        cout << "Некорректный ввод. Повторите попытку.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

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

bool isSorted(const vector<int>& array) {
    for (int i = 1; i < static_cast<int>(array.size()); ++i) {
        if (array[i - 1] > array[i]) {
            return false;
        }
    }
    return true;
}

vector<int> createRandomArray(int size, int minimum, int maximum,
                              mt19937& generator) {
    uniform_int_distribution<int> distribution(minimum, maximum);
    vector<int> array(size);

    for (int& value : array) {
        value = distribution(generator);
    }
    return array;
}

void printArray(const vector<int>& array) {
    for (int value : array) {
        cout << value << ' ';
    }
    cout << '\n';
}

RunResult measureOneRun(const vector<int>& source) {
    vector<int> workingArray = source;

    auto start = chrono::steady_clock::now();
    heapSort(workingArray);
    auto finish = chrono::steady_clock::now();

    double milliseconds = chrono::duration<double, std::milli>(finish - start).count();
    return {milliseconds, isSorted(workingArray)};
}

void sortUserArray() {
    int size = readInt("Enter array size (1 to 100000): ",
                       1, 100000);
    vector<int> array(size);

    cout << "Enter array elements:\n";
    for (int i = 0; i < size; ++i) {
        cin >> array[i];
    }

    cout << "Original array: ";
    printArray(array);

    auto start = chrono::steady_clock::now();
    heapSort(array);
    auto finish = chrono::steady_clock::now();
    double milliseconds = chrono::duration<double, std::milli>(finish - start).count();

    cout << "Sorted array: ";
    printArray(array);
    cout << "Sortedness test: "
         << (isSorted(array) ? "array is sorted." : "error found/.")
         << '\n';
    cout << fixed << setprecision(3);
    cout << "Sort time: " << milliseconds << " ms\n";
}

void runBenchmark() {
    const vector<int> sizes = {10000, 100000, 1000000};
    const vector<pair<int, int>> ranges = {
        {-10, 10}, {-1000, 1000}, {-100000, 100000}
    };

    // Фиксированное зерно делает наборы данных воспроизводимыми.
    mt19937 generator(20261130);

    cout << fixed << setprecision(3);
    cout << "\nResults (ms; only heapsort is measured):\n";
    cout << left << setw(18) << "Size"
         << setw(27) << "Range"
         << setw(16) << "Boot 1"
         << setw(16) << "Boot 2"
         << setw(16) << "Boot 3"
         << setw(16) << "Average"
         << "Test\n";

    for (int size : sizes) {
        for (const pair<int, int>& range : ranges) {
            vector<int> source = createRandomArray(size, range.first, range.second,
                                                    generator);
            vector<double> times;
            bool allSorted = true;

            for (int run = 0; run < NUMBER_OF_RUNS; ++run) {
                RunResult result = measureOneRun(source);
                times.push_back(result.milliseconds);
                allSorted = allSorted && result.sorted;
            }

            double average = (times[0] + times[1] + times[2]) / NUMBER_OF_RUNS;
            string rangeText = "[" + to_string(range.first) + "; " +
                               to_string(range.second) + "]";

            cout << left << setw(18) << size
                 << setw(27) << rangeText
                 << setw(16) << times[0]
                 << setw(16) << times[1]
                 << setw(16) << times[2]
                 << setw(16) << average
                 << (allSorted ? "OK" : "ERROR") << '\n';
        }
    }
}

int main() {
    cout << "Heapsort\n"
         << "1 - sort written array\n"
         << "2 - do an experiment with 9 randomized arrays\n"
         << "3 - do both\n";

    int choice = readInt("Choose option: ", 1, 3);

    if (choice == 1 || choice == 3) {
        sortUserArray();
    }
    if (choice == 2 || choice == 3) {
        runBenchmark();
    }

    return 0;
}
