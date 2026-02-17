#include "DataFrame.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

using namespace std;

bool DataFrame::loadCSV(const string& filename) {
    ifstream file(filename);
    if(!file.is_open())
    return false;

    string line;

    if (getline(file, line)) {
        stringstream ss(line);
        string cell;
        while(getline(ss, cell, ',')) {
            headers.push_back(cell);
        }
    }

    while (getline(file, line)) {
        stringstream ss(line);
        string cell;
        vector<string> row;

        while (getline(ss, cell, ',')) {
            row.push_back(cell);
        }
        data.push_back(row);
    }
    return true;
}

vector<double> DataFrame::getColumnAsDouble(const string& columnName) const {
    vector<double> col;
    int index = -1;

    for (int i = 0; i < headers.size(); i++) {
        if (headers[i] == columnName) {
            index = i;
            break;
        }
    }

    if (index == -1) return col;

    for (const auto& row : data) {
        col.push_back(stod(row[index]));
    }

    return col;
}

double DataFrame::mean(const string& columnName) const {
    auto col = getColumnAsDouble(columnName);
    double sum = 0;

    for (double val : col) sum += val;

    return sum / col.size();
}

double DataFrame::median(const string& columnName) const {
    auto col = getColumnAsDouble(columnName);

    sort(col.begin(), col.end());

    int n = col.size();

    if (n % 2 == 0)
        return (col[n/2 - 1] + col[n/2]) / 2.0;
    else
        return col[n/2];
}

vector<vector<string>> DataFrame::filterGreaterThan(
    const string& columnName, double threshold) const {

    vector<vector<string>> result;
    int index = -1;

    for (int i = 0; i < headers.size(); i++) {
        if (headers[i] == columnName) {
            index = i;
            break;
        }
    }

    if (index == -1) return result;

    for (const auto& row : data) {
        double val = stod(row[index]);
        if (val > threshold) {
            result.push_back(row);
        }
    }

    return result;
}
