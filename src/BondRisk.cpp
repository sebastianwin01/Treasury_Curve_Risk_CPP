#include "treasury/BondRisk.h"
#include "treasury/BondPricing.h"

namespace treasury {

    double dv01(const Bond& bond, double annualYtmDecimal) {

        const double h = 0.0001;

        const double priceDown = priceFromYTM(bond, annualYtmDecimal - h);
        const double priceUp = priceFromYTM(bond, annualYtmDecimal + h);

        return (priceDown - priceUp) / 2.0;
    }

    double modifiedDuration(const Bond& bond, double annualYtmDecimal) {

        const double price = priceFromYTM(bond, annualYtmDecimal);
        const double bondDV01 = dv01(bond, annualYtmDecimal);

        return bondDV01 / (price * 0.0001);
    }

    double convexity(const Bond& bond, double annualYtmDecimal) {

        const double h = 0.0001;

        const double price = priceFromYTM(bond, annualYtmDecimal);
        const double priceDown = priceFromYTM(bond, annualYtmDecimal - h);
        const double priceUp = priceFromYTM(bond, annualYtmDecimal + h);

        return (priceDown + priceUp - 2.0 * price) / (price * h * h);
    }
}