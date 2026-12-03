#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

long double fieldSpeed, forestSpeed, boundaryY;

long double calculateTravelTime(long double x) {
    long double fieldDistance = sqrt((x-0)*(x-0) + (boundaryY-1)*(boundaryY-1));
    long double forestDistance = sqrt((1-x)*(1-x) + (0-boundaryY)*(0-boundaryY));
    return fieldDistance / fieldSpeed + forestDistance / forestSpeed;
}

int main() {
    cin >> fieldSpeed >> forestSpeed >> boundaryY;

    long double left = 0, right = 1;
    for(int i = 0; i < 300; i++) {
        long double firstThird = left + (right-left)/3;
        long double secondThird = right - (right-left)/3;

        long double firstTime = calculateTravelTime(firstThird);
        long double secondTime = calculateTravelTime(secondThird);

        if(firstTime < secondTime) {
            right = secondThird;
        } else {
            left = firstThird;
        }
    }

    cout << fixed << setprecision(8) << left;

    return 0;
}
