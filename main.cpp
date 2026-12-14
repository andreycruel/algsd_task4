#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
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
        if (cin.eof() || cin.bad()) {
            throw runtime_error("Input ended.");
        }

        cout << "Incorrect input. Try again.\n";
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

void printArray(const vector<int>& array) {
    for (int value : array) {
        cout << value << ' ';
    }
    cout << '\n';
}

RunResult measureOneRun(vector<int>& array) {
    auto start = chrono::steady_clock::now();
    heapSort(array);
    auto finish = chrono::steady_clock::now();

    double milliseconds = chrono::duration<double, milli>(finish - start).count();
    return {milliseconds, isSorted(array)};
}

void sortUserArray() {
    int size = readInt("Enter array size (1 to 100000): ", 1, 100000);
    vector<int> array(size);

    cout << "Enter array elements:\n";
    for (int& value : array) {
        if (!(cin >> value)) {
            throw runtime_error("Expected an integer.");
        }
    }

    cout << "Original array: ";
    printArray(array);

    RunResult result = measureOneRun(array);
    cout << "Sorted array: ";
    printArray(array);
    if (!result.sorted) {
        throw runtime_error("Sorting failed.");
    }
    cout << "Sortedness test: OK\n";
    cout << fixed << setprecision(6) << "Sort time: " << result.milliseconds << " ms\n";
}

vector<int> readArray(const filesystem::path& path, int size, int minimum, int maximum) {
    ifstream file(path);
    if (!file) {
        throw runtime_error("Cannot open " + path.string());
    }

    int count;
    if (!(file >> count) || count != size) {
        throw runtime_error("Wrong array size in " + path.string());
    }

    vector<int> array(size);
    for (int& value : array) {
        if (!(file >> value)) {
            throw runtime_error("Missing or invalid number in " + path.string());
        }
        if (value < minimum || value > maximum) {
            throw runtime_error("Value out of range in " + path.string());
        }
    }

    file >> ws;
    if (file.bad() || !file.eof()) {
        throw runtime_error("Unexpected data or read error in " + path.string());
    }
    return array;
}

void runBenchmark(const filesystem::path& folder) {
    const vector<int> sizes = {10000, 100000, 1000000};
    const vector<pair<int, int>> ranges = {
        {-10, 10}, {-1000, 1000}, {-100000, 100000}
    };

    ostringstream report;
    report << "# Heap sort benchmark\n\n"
           << "Each run starts with a fresh copy of the same input array. "
           << "Only heapSort is timed with steady_clock. All times are in milliseconds.\n\n"
           << "| Size | Range |";
    cout << "\nHeap sort (ms)\n" << left << setw(10) << "Size" << setw(21) << "Range";
    for (int run = 1; run <= NUMBER_OF_RUNS; ++run) {
        cout << setw(13) << "Run " + to_string(run);
        report << " Run " << run << " |";
    }
    cout << setw(13) << "Average" << "Check\n";
    report << " Average | Check |\n|---:|:---:|";
    for (int run = 0; run < NUMBER_OF_RUNS; ++run) {
        report << "---:|";
    }
    report << "---:|:---:|\n";

    cout << fixed << setprecision(6);
    report << fixed << setprecision(6);
    int completed = 0;

    for (int size : sizes) {
        for (const auto& range : ranges) {
            int minimum = range.first;
            int maximum = range.second;
            string name = "array_" + to_string(size) + "_" + to_string(minimum)
                          + "_" + to_string(maximum) + ".txt";
            const vector<int> source = readArray(folder / name, size, minimum, maximum);
            string rangeText = "[" + to_string(minimum) + "; " + to_string(maximum) + "]";
            cout << setw(10) << size << setw(21) << rangeText;
            report << "| " << size << " | " << rangeText << " |";

            double total = 0.0;
            for (int run = 0; run < NUMBER_OF_RUNS; ++run) {
                vector<int> workingArray = source;
                RunResult result = measureOneRun(workingArray);
                if (!result.sorted) {
                    throw runtime_error("Sorting failed for " + name);
                }
                total += result.milliseconds;
                ++completed;
                cout << setw(13) << result.milliseconds;
                report << " " << result.milliseconds << " |";
            }

            double average = total / NUMBER_OF_RUNS;
            cout << setw(13) << average << "OK\n";
            report << " " << average << " | OK |\n";
        }
    }

    report << "\nAll " << completed << " runs passed the nondecreasing order check.\n";
    ofstream output("heapsort_benchmark.md");
    if (!output) {
        throw runtime_error("Cannot create heapsort_benchmark.md");
    }
    output << report.str();
    output.close();
    if (!output) {
        throw runtime_error("Cannot write heapsort_benchmark.md");
    }
    cout << "Report saved to heapsort_benchmark.md\n";
}

int main(int argc, char* argv[]) {
    try {
        if (argc > 1) {
            if (string(argv[1]) != "--benchmark" || argc > 3) {
                cerr << "Usage: heapsort [--benchmark [folder]]\n";
                return 1;
            }
            runBenchmark(argc == 3 ? argv[2] : "test_data");
            return 0;
        }

        cout << "Heap sort\n"
             << "1 - Sort an array manually\n"
             << "2 - Run benchmark from test_data\n"
             << "3 - Do both\n";

        int choice = readInt("Choose option: ", 1, 3);
        if (choice == 1 || choice == 3) {
            sortUserArray();
        }
        if (choice == 2 || choice == 3) {
            runBenchmark("test_data");
        }
    } catch (const exception& error) {
        cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
