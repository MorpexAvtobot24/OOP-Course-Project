#pragma once
#include "common.h"

namespace ConstructionFirmSystem {

    class IBuilding {
    public:
        virtual string GetDescription() const = 0;
        virtual ~IBuilding() = default;
    };

    class Building : public IBuilding {
    protected:
        string buildingType_;
    public:
        Building(const string& type) : buildingType_(type) {}

        string GetDescription() const override {
            return "Загальна будова: " + buildingType_;
        }
        virtual ~Building() override = default;
    };

    class CommercialBuilding : public Building {
    public:
        CommercialBuilding(const string& subtype) : Building(TYPE_COMMERCIAL_BASE + " - " + subtype) {}
        string GetDescription() const override {
            return "Комерційна будова (Офіс/Склад)";
        }
        double CalculateCommercialTax(double baseTax) const { return baseTax * 1.5; }
    };

    class ResidentialBuilding : public Building {
    public:
        ResidentialBuilding(const string& subtype) : Building(TYPE_RESIDENTIAL_BASE + " - " + subtype) {}
        string GetDescription() const override {
            return "Житлова будова (Будинок/Квартира)";
        }
        double CalculateResidentialTax(double baseTax) const { return baseTax * 0.8; }
    };

}