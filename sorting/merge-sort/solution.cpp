#include <iostream>
#include <vector>
using namespace std;

vector<int> merge(const vector<int>& firstHalf, const vector<int>& lastHalf) {
    vector<int> sssorted(firstHalf.size() + lastHalf.size());

    int firstHalfIndex = 0;
    int lastHalfIndex = 0;
    int resultIndex = 0;

    while(firstHalfIndex < firstHalf.size() && lastHalfIndex < lastHalf.size()) {
        if(firstHalf[firstHalfIndex] < lastHalf[lastHalfIndex]) {
            sssorted[resultIndex] = firstHalf[firstHalfIndex];
            firstHalfIndex++;
        } else {
            sssorted[resultIndex] = lastHalf[lastHalfIndex];
            lastHalfIndex++;
        }
        resultIndex++;
    }

    while(firstHalfIndex < firstHalf.size()) {
        sssorted[resultIndex] = firstHalf[firstHalfIndex];
        resultIndex++;
        firstHalfIndex++;
    }

    while(lastHalfIndex < lastHalf.size()) {
        sssorted[resultIndex] = lastHalf[lastHalfIndex];
        resultIndex++;
        lastHalfIndex++;
    }
    
    return sssorted;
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
    
    vector<int> userInput(n);
    for(int i = 0; i < n; i++) {
        int t;
        cin >> t;
        userInput[i] = t;
    }

    vector<int> ans = mergeSort(userInput);
    for(int i:ans) {
        cout << i << " ";
    }

    return 0;
}