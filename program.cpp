#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include "rapidcsv.h"

using namespace std;

int main() {
    priority_queue<int, vector<int>, greater<int>> waiting;
    unordered_map<string, int> available_seats;
    unordered_map<string, priority_queue<int>> currently_holding;
    unordered_map<int, queue<string>> preferences;
    unordered_map<string, pair<string, string>> courses_details;
    unordered_map<int, string> allocations;

    rapidcsv::Document fcourses("courses.csv", rapidcsv::LabelParams(-1, -1));
    int rows = fcourses.GetRowCount();
    for (int i=0;i<rows;i++) {
        vector<string> row = fcourses.GetRow<string>(i);
        string course_code = row[0];
        string univ_name = row[1];
        string course_name = row[2];
        int seats = stoi(row[3]);
        available_seats[course_code] = seats;
        courses_details[course_code] = pair<string, string>(univ_name, course_name);
    }

    rapidcsv::Document fpreferences("preferences.csv", rapidcsv::LabelParams(-1, -1));
    rows = fpreferences.GetRowCount();
    for (int i=0;i<rows;i++) {
        vector<string> row = fpreferences.GetRow<string>(i);
        int rank = stoi(row[0]);
        string roll_no = row[1];
        int total_preferences = row.size()-2;
        for (int j=0;j<total_preferences;j++) preferences[rank].push(row[j+2]);
        waiting.push(rank);
        allocations[rank] = "Not allocated any seat";
    }

    while (!waiting.empty()) {
        unordered_map<string, queue<int>> applications;
        while (!waiting.empty()) {
            int student = waiting.top();
            waiting.pop();
            if (preferences[student].empty()) continue;
            applications[preferences[student].front()].push(student);
            preferences[student].pop();
        }
        for (pair<string, queue<int>> course_pair: applications) {
            string course = course_pair.first;
            while (available_seats[course]&&!applications[course].empty()) {
                available_seats[course]--;
                currently_holding[course].push(applications[course].front());
                applications[course].pop();
            }
            const bool condition1 = !currently_holding[course].empty();
            while (!applications[course].empty()&&condition1&&applications[course].front()<currently_holding[course].top()) {
                int student = currently_holding[course].top();
                if (!preferences[student].empty()) waiting.push(student);
                currently_holding[course].pop();
                currently_holding[course].push(applications[course].front());
                applications[course].pop();
            }
            while (!applications[course].empty()) {
                int student = applications[course].front();
                if (!preferences[student].empty()) waiting.push(student);
                applications[course].pop();
            }
        }
    }

    cout << currently_holding.size() << endl;

    for (pair<string, priority_queue<int>> final_allocations: currently_holding) {
        string course = final_allocations.first;
        cout << course << " has the students : ";
        while (!currently_holding[course].empty()) {
            cout << currently_holding[course].top() << ", ";
            currently_holding[course].pop();
        }
        cout << endl;
    }

    return 0;
}
