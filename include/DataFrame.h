#ifndef DATAFRAME_H
#define DATAFRAME_H

#include <vector>
#include <string>

using namespace std;

class DataFrame {
private:
    vector<string> headers;
    vector<vector<string>> data;

public:
    bool loadCSV(const string& filename);

    void print() const;

    vector<double> getColumnAsDouble(const string& columnName) const;

    double mean(const string& columnName) const;
    double median(const string& columnName) const;

    vector<vector<string>> filterGreaterThan(const string& columnName, double threshold) const;
};

#endif