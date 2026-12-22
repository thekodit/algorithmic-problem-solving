#include <iostream>
#include <vector>
using namespace std;

vector<int> merge(const vector<int>& left, const vector<int>& right) {
    vector<int> merged(left.size() + right.size());

    int leftIndex = 0;
    int rightIndex = 0;
    int resultIndex = 0;

    while(leftIndex < left.size() && rightIndex < right.size()) {
        if(left[leftIndex] < right[rightIndex]) {
            merged[resultIndex] = left[leftIndex];
            leftIndex++;
        } else {
            merged[resultIndex] = right[rightIndex];
            rightIndex++;
        }
        resultIndex++;
    }

    while(leftIndex < left.size()) {
        merged[resultIndex] = left[leftIndex];
        resultIndex++;
        leftIndex++;
    }

    while(rightIndex < right.size()) {
        merged[resultIndex] = right[rightIndex];
        resultIndex++;
        rightIndex++;
    }
    
    return merged;
}

vector<int> mergeSort(const vector<int>& arr) {
    if(arr.size() <= 1) {
        return arr;
    }

    int mid = arr.size() / 2;

    vector<int> left(mid), right(arr.size() - (mid));

    for(int i = 0; i < mid; i++) {
        left[i] = arr[i];
    }
    for(int i = mid; i < arr.size(); i++) {
        right[i - mid] = arr[i];
    }

    return merge(mergeSort(left), mergeSort(right));
}

int main() {
    int n;
    cin >> n;
    
    vector<int> numbers(n);
    for(int i = 0; i < n; i++) {
        int number;
        cin >> number;
        numbers[i] = number;
    }

    vector<int> sortedNumbers = mergeSort(numbers);
    for(int i:sortedNumbers) {
        cout << i << " ";
    }

    return 0;
}