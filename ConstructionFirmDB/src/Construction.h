#pragma once
#include "common.h"

namespace ConstructionFirmSystem {

    class Construction {
    private:
        string type_;
        string clientName_;
        double cost_;
        double deposit_;
        double unpaidAmount_;

    public:
        Construction() : type_(""), clientName_(""), cost_(MIN_COST_VALUE), deposit_(MIN_AMOUNT_VALUE), unpaidAmount_(MIN_AMOUNT_VALUE) {}
        Construction(const string& type, const string& clientName, double cost, double deposit, double unpaidAmount);

        ~Construction() {
        }

        string GetType() const { return type_; }
        string GetClientName() const { return clientName_; }
        double GetCost() const { return cost_; }
        double GetDeposit() const { return deposit_; }
        double GetUnpaidAmount() const { return unpaidAmount_; }

        void SetType(const string& type) { type_ = type; }
        void SetClientName(const string& clientName) { clientName_ = clientName; }
        void SetCost(double cost) { cost_ = cost; }
        void SetDeposit(double deposit) { deposit_ = deposit; }
        void SetUnpaidAmount(double unpaidAmount) { unpaidAmount_ = unpaidAmount; }

        void DisplayInfo() const;
        bool IsFullyPaid() const;
        double CalculateRemainingPayment() const;
        void UpdatePayment(double amount);
        string ToCSVString() const;

        static bool CompareByUnpaid(const Construction& a, const Construction& b);
    };

}