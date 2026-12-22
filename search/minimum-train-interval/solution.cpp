#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

double dist(vector<vector<double>>& schedule, double remainingTime, int segmentIndex = 0) {
    if(segmentIndex >= schedule.size()) {
        return 0;
    }
    if(remainingTime - schedule[segmentIndex][0] < 0) {
        return remainingTime*schedule[segmentIndex][1];
    }
    return schedule[segmentIndex][0]*schedule[segmentIndex][1] + dist(schedule, remainingTime-schedule[segmentIndex][0], segmentIndex+1);
}

int main() {
    int minGap, segmentCount;
    cin >> minGap >> segmentCount;

    vector<vector<double>> schedule(segmentCount, vector<double>(2));

    for(int segmentIndex = 0; segmentIndex < segmentCount; segmentIndex++) {
        double duration, speed;
        cin >> duration;
        cin >> speed;

        schedule[segmentIndex][0] = duration;
        schedule[segmentIndex][1] = speed;
    }

    double tripDuration = 0;
    for(int segmentIndex = 0; segmentIndex < segmentCount; segmentIndex++) {
        tripDuration += schedule[segmentIndex][0];
    }

    double lowerBound = 0, upperBound = tripDuration, bestDelay = tripDuration;
    for(int iteration = 0; iteration < 45; iteration++) {
        double delay = (lowerBound+upperBound) / 2;
        bool isSafe = true;

        double boundaryTime = 0;
        for(int segmentIndex = 0; segmentIndex < segmentCount; segmentIndex++) {
            if(boundaryTime >= delay) {
                // cout << dist(schedule, boundaryTime) << " (" << boundaryTime << ")"  << " : " << dist(schedule, boundaryTime - delay) << " (" << boundaryTime - delay << ")" << " M: " << delay << '\n';
                if(dist(schedule, boundaryTime) - dist(schedule, boundaryTime - delay) < minGap) {
                    isSafe = false;
                    break;
                }
            }
            if(boundaryTime+delay <= tripDuration) {
                if(dist(schedule, boundaryTime+delay) - dist(schedule, boundaryTime) < minGap) {
                    isSafe = false;
                    break;
                }
            }

            // cout << boundaryTime << " ";
            boundaryTime += schedule[segmentIndex][0];
            if(boundaryTime == tripDuration) {
                if(dist(schedule, boundaryTime) - dist(schedule, boundaryTime - delay) < minGap) {
                    isSafe = false;
                    break;
                }      
            }
        }

        
        if(isSafe == true) {
            upperBound = delay;
            bestDelay = delay;
        } else {
            lowerBound = delay;
        }
        
    }
    
    cout << fixed << setprecision(6) << bestDelay ;

    return 0;
}
