
#include <iostream>
using namespace std;

int main() {
    int arraySize, queryCount, target, currentValue;
    cin >> arraySize >> queryCount >> target;

    int firstValue;
    cout << "? " << 1 << endl;
    cout.flush();
    cin >> firstValue;

    int pivotLeft = 0, pivotRight = arraySize - 1;
    int pivotMiddle, pivotMiddleValue;

    while (pivotLeft <= pivotRight) {
        pivotMiddle = (pivotLeft + pivotRight) / 2;

        cout << "? " << pivotMiddle + 1 << endl;
        cout.flush();
        cin >> pivotMiddleValue;

        if (pivotMiddleValue >= firstValue) {
            pivotLeft = pivotMiddle + 1;
        } else {
            pivotRight = pivotMiddle - 1;
        }
    }

    int minValue, maxValue;

    if (pivotLeft < arraySize) {
        cout << "? " << pivotLeft + 1 << endl;
        cout.flush();
        cin >> minValue;

        cout << "? " << pivotRight + 1 << endl;
        cout.flush();
        cin >> maxValue;
    }

    for (int queryIndex = 0; queryIndex < queryCount; queryIndex++) {
        if (queryIndex != 0) {
            cin >> target;
        }

        bool found = false;

        int searchLeft = 1, searchRight = arraySize;
        int searchMiddle;

        if (pivotLeft < arraySize) {
            if (target == minValue) {
                cout << "! " << pivotLeft + 1 << endl;
                continue;
            }

            if (target == maxValue) {
                cout << "! " << pivotRight + 1 << endl;
                continue;
            }

            if (firstValue <= target && target < maxValue) {
                searchRight = pivotRight;
            } else {
                searchLeft = pivotLeft + 1;
            }
        }

        while (searchLeft <= searchRight) {
            searchMiddle = (searchLeft + searchRight) / 2;

            cout << "? " << searchMiddle << endl;
            cin >> currentValue;

            if (target == currentValue) {
                cout << "! " << searchMiddle << endl;
                found = true;
                break;
            } else if (target < currentValue) {
                searchRight = searchMiddle - 1;
            } else if (target > currentValue) {
                searchLeft = searchMiddle + 1;
            }
        }

        if (found == false) {
            cout << "! " << -1 << endl;
        }
    }
}
