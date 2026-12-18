#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

bool readSizes(const string& label, vector<int>& sizes) {
    string line;
    while (true) {
        cout << label << " (KB, separated by commas): ";
        if (!getline(cin, line)) return false;

        stringstream input(line);
        vector<int> values;
        int size;
        char separator;
        while (input >> size && size >= 1 && size <= 1000000 && values.size() < 100) {
            values.push_back(size);
            input >> ws;
            if (input.eof()) {
                sizes = values;
                return true;
            }
            if (!(input >> separator) || separator != ',') break;
        }
        cout << "Enter 1 to 100 whole numbers from 1 to 1000000.\n";
    }
}

void simulate(const string& method, vector<int> freeSpace, const vector<int>& processes) {
    int allocated = 0;
    cout << "\n" << method << "\n";
    cout << "Process\tSize (KB)\tBlock\tFree KB before -> after\n";

    for (int p = 0; p < static_cast<int>(processes.size()); p++) {
        int size = processes[p];
        int chosen = -1;
        for (int b = 0; b < static_cast<int>(freeSpace.size()); b++) {
            if (freeSpace[b] < size) continue;
            if (method == "First Fit") {
                chosen = b;
                break;
            }
            if (chosen == -1 ||
                (method == "Best Fit" && freeSpace[b] < freeSpace[chosen]) ||
                (method == "Worst Fit" && freeSpace[b] > freeSpace[chosen])) {
                chosen = b;
            }
        }

        cout << "P" << p + 1 << "\t" << size << "\t\t";
        if (chosen == -1) {
            cout << "Unallocated\n";
        } else {
            int before = freeSpace[chosen];
            freeSpace[chosen] -= size;
            allocated++;
            cout << "B" << chosen + 1 << "\t" << before << " -> " << freeSpace[chosen] << "\n";
        }
    }

    int totalFree = 0;
    cout << "Remaining memory:";
    for (int b = 0; b < static_cast<int>(freeSpace.size()); b++) {
        cout << "  B" << b + 1 << "=" << freeSpace[b] << " KB";
        totalFree += freeSpace[b];
    }
    cout << "\nAllocated: " << allocated << "/" << processes.size()
         << " | Total free: " << totalFree << " KB\n";
}

int main() {
    vector<int> blocks, processes;
    cout << "Memory Allocation Simulator\n";
    if (!readSizes("Memory blocks", blocks)) return 0;
    if (!readSizes("Process sizes", processes)) return 0;
    simulate("First Fit", blocks, processes);
    simulate("Best Fit", blocks, processes);
    simulate("Worst Fit", blocks, processes);
    return 0;
}
