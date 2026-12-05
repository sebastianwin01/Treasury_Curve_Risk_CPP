#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>

#include "treasury/Bond.h"
#include "treasury/BondPricing.h"

int main() {

    std::ifstream file("data/latest_curve.csv");

    if (!file.is_open()) {
        std::cerr << "Could not open yield curve file.\n";
        return 1;
    }

    std::map<int, double> yields;

    std::string line;

    // Saltar header: maturity,ytm
    std::getline(file, line);

    while (std::getline(file, line)) {

        std::stringstream ss(line);

        std::string maturityText;
        std::string ytmText;

        std::getline(ss, maturityText, ',');
        std::getline(ss, ytmText, ',');

        int maturity = std::stoi(maturityText);
        double ytm = std::stod(ytmText);

        yields[maturity] = ytm;
    }

    file.close();

    std::cout << "2Y yield: " << yields[2] << '\n';
    std::cout << "10Y yield: " << yields[10] << '\n';

    treasury::Bond bond2Y(100.0, 0.04, 2.0, 2);
    treasury::Bond bond10Y(100.0, 0.04, 10.0, 2);

    double price2Y = treasury::priceFromYTM(bond2Y, yields.at(2));
    double price10Y = treasury::priceFromYTM(bond10Y, yields.at(10));

    std::cout << "2Y bond price: " << price2Y << '\n';
    std::cout << "10Y bond price: " << price10Y << '\n';

    return 0;
}