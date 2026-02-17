#include <iostream>
#include "DataFrame.h" 

int main() {
    DataFrame df;

    if (!df.loadCSV("data/sample.csv")) {
        std::cout << "Error loading file\n";
        return 1;
    }

    std::cout << "Mean Score: " << df.mean("Score") << std::endl;
    std::cout << "Median Score: " << df.median("Score") << std::endl;

    auto filtered = df.filterGreaterThan("Score", 80);

    std::cout << "\nStudents with Score > 80:\n";
    for (const auto& row : filtered) {
        for (const auto& val : row) {
            std::cout << val << " ";
        }
        std::cout << std::endl;
    }

    return 0;
}
