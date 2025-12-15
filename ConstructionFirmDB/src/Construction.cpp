#include "Construction.h"
#include <stdexcept>
#include <cmath>

namespace ConstructionFirmSystem {

Construction::Construction(const string& type, const string& clientName, double cost, double deposit, double unpaidAmount)
    : type_(type), clientName_(clientName), cost_(cost), deposit_(deposit), unpaidAmount_(unpaidAmount) {

    double calculated_unpaid = cost_ - deposit_;

    if (unpaidAmount_ < calculated_unpaid) {
        unpaidAmount_ = calculated_unpaid;
    }
    if (unpaidAmount_ < MIN_AMOUNT_VALUE) {
        unpaidAmount_ = MIN_AMOUNT_VALUE;
    }
}

void Construction::DisplayInfo() const {
    cout << "  Тип: " << type_
         << " - Клієнт: " << clientName_
         << " - Вартість: " << fixed << setprecision(2) << cost_
         << " - Внесок: " << fixed << setprecision(2) << deposit_
         << " - Неоплачено: " << fixed << setprecision(2) << unpaidAmount_ << endl;
}

bool Construction::IsFullyPaid() const {
    return unpaidAmount_ <= MIN_ZERO_CHECK;
}

double Construction::CalculateRemainingPayment() const {
    return unpaidAmount_;
}

void Construction::UpdatePayment(double amount) {
    if (amount > MIN_AMOUNT_VALUE) {
        deposit_ += amount;
        unpaidAmount_ -= amount;
        if (unpaidAmount_ < MIN_AMOUNT_VALUE) {
            unpaidAmount_ = MIN_AMOUNT_VALUE;
        }
    }
}

string Construction::ToCSVString() const {
    stringstream ss;
    ss << type_ << CSV_DELIMITER
       << clientName_ << CSV_DELIMITER
       << fixed << setprecision(2) << cost_ << CSV_DELIMITER
       << fixed << setprecision(2) << deposit_ << CSV_DELIMITER
       << fixed << setprecision(2) << unpaidAmount_;
    return ss.str();
}

bool Construction::CompareByUnpaid(const Construction& a, const Construction& b) {
    return a.unpaidAmount_ < b.unpaidAmount_;
}

}