//Exercise 2: running log

#include <iostream>
#include <string>
#include <vector>

struct Run {
    std::string day;
    double km;
    
};

int main() {
    std::vector<Run> week;
    week.push_back({"Mon", 5.0});
    week.push_back({"Tue", 7.5});
    week.push_back({"Wed", 6.0});
    week.push_back({"Thu", 10.0});

    double total_km = 0;
    for(unsigned int i = 0; i < week.size(); ++i) {
        std::cout<< week[i].day << " " << week[i].km << "\n";
        total_km += week[i].km;
    }
    std::cout << "Total km: " << total_km << "\n";

    
    for(unsigned int i = 1; i < week.size(); ++i) {
        double km_difference = week[i].km - week[i - 1].km;
        if (km_difference < 0) {
            std::cout << "Today I ran " << km_difference * (-1) << "km less than yesterday." << "\n";
        }
        else {
            std::cout  << "Today I ran " << km_difference << "km more than yesterday." << "\n";
        }
        
    }
    return 0;
}