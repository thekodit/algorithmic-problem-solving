#include <iostream>
#include <vector>
using namespace std;

int indexOfMedian(const vector<int>& numbers, int leftIndex, int middleIndex, int rightIndex) {
    if((numbers[leftIndex] <= numbers[middleIndex] && numbers[middleIndex] <= numbers[rightIndex]) ||
    (numbers[rightIndex] <= numbers[middleIndex] && numbers[middleIndex] <= numbers[leftIndex])) {
        return middleIndex;
    } else if((numbers[middleIndex] <= numbers[leftIndex] && numbers[leftIndex] <= numbers[rightIndex]) ||
    (numbers[rightIndex] <= numbers[leftIndex] && numbers[leftIndex] <= numbers[middleIndex])) {
        return leftIndex;
    } else {
        return rightIndex;
    }
}

void quickSort(vector<int>& numbers, int left, int right) {
    if(left < right) {
        int pivotIndex = indexOfMedian(numbers, left, (left+right)/2, right);
        int pivot = numbers[pivotIndex];

        int leftBoundary = left, currentIndex = left, rightBoundary = right;

        while(currentIndex <= rightBoundary) {
            if(numbers[currentIndex] < pivot) {
                int temp = numbers[currentIndex];
                numbers[currentIndex] = numbers[leftBoundary];
                numbers[leftBoundary] = temp;
                leftBoundary++, currentIndex++;
            } else if(numbers[currentIndex] == pivot) {
                currentIndex++;
            } else {
                int temp = numbers[currentIndex];
                numbers[currentIndex] = numbers[rightBoundary];
                numbers[rightBoundary] = temp;
                rightBoundary--;
            }
        }

        quickSort(numbers, left, leftBoundary-1);
        quickSort(numbers, rightBoundary+1, right);
    }
}

int main() {
    int n;
    cin >> n;

    vector<int> numbers(n);
    for(int currentIndex = 0; currentIndex < n; currentIndex++) {
        int number;
        cin >> number;
        numbers[currentIndex] = number;
    }
    
    quickSort(numbers, 0, numbers.size()-1);
    
    for(int number: numbers) {
        cout << number << " ";
    }

    return 0;
}
