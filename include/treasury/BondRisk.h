#pragma once

#include "treasury/Bond.h"

namespace treasury {

    double dv01(const Bond& bond, double annualYtmDecimal);
    double modifiedDuration(const Bond& bond, double annualYtmDecimal);
    double convexity(const Bond& bond, double annualYtmDecimal);

}