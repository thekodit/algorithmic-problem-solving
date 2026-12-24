#include <iostream>
#include <vector>
using namespace std;

void heapify(vector<int>& numbers, int rootIndex, int size) {
    int leftChildIndex = 2*rootIndex + 1;
    int rightChildIndex = 2*rootIndex + 2;
    int largestIndex = rootIndex;

    if(leftChildIndex < size && numbers[rootIndex] < numbers[leftChildIndex]) {
        largestIndex = leftChildIndex;
    }
    if(rightChildIndex < size && numbers[largestIndex] < numbers[rightChildIndex]) {
        largestIndex = rightChildIndex;
    }

    if(largestIndex != rootIndex) {
        int temp = numbers[largestIndex];
        numbers[largestIndex] = numbers[rootIndex];
        numbers[rootIndex] = temp;
        heapify(numbers, largestIndex, size);
    }
}

void maxBinaryHeap(vector<int>& vec) {
    for(int i = vec.size()/2 - 1; i > -1; i--) {
        heapify(vec, i, vec.size());
    }
}

int main() {
    int n;
    cin >> n;

    vector<int> numbers(n);
    for(int i = 0; i < n; i++) {
        cin >> numbers[i];
    }

    maxBinaryHeap(numbers);

    for(int i = numbers.size()-1; i > 0; i--) {
        int temp = numbers[0];
        numbers[0] = numbers[i];
        numbers[i] = temp;
        heapify(numbers, 0, i);
    }

    for(int i: numbers) {
        cout << i << " ";
    }

    return 0;
}
