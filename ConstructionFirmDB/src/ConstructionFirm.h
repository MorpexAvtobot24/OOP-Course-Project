#pragma once
#include "Construction.h"
#include <vector>
#include <string>
#include <map>
#include <iomanip>

namespace ConstructionFirmSystem {

    class ConstructionFirm {
    private:
        vector<Construction> constructions_;
        string dataFilename_;

        void SaveData() const;
        void LoadData();

    public:
        ConstructionFirm(const string& filename);
        ~ConstructionFirm() { SaveData(); }

        const vector<Construction>& GetConstructions() const { return constructions_; }

        void AddConstruction(const Construction& newConstruction);
        bool EditConstruction(int index, const Construction& updatedConstruction);
        bool DeleteConstruction(int index);
        void DisplayAll() const;

        vector<Construction> Search(const string& clientName) const;
        void FilterByUnpaidAmount(double maxUnpaid) const;

        void SortByUnpaidAmount();

        void FindClientWithMinUnpaid() const;
        void FindMostFrequentType(int minOrders = MIN_FREQUENT_ORDERS) const;
    };

}