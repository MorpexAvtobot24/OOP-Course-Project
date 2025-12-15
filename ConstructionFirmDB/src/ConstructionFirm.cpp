#include "ConstructionFirm.h"
#include <sstream>
#include <algorithm>
#include <limits>
#include <map>
#include <iomanip>

namespace ConstructionFirmSystem {

Construction ParseConstructionFromCSV(const string& line) {
    stringstream ss(line);
    string segment;
    vector<string> segments;
    while (getline(ss, segment, CSV_DELIMITER)) {
        segments.push_back(segment);
    }

    if (segments.size() != EXPECTED_CSV_FIELDS) {
        throw runtime_error(ERR_CSV_FORMAT);
    }

    if (segments[2].empty() || segments[3].empty() || segments[4].empty()) {
        throw runtime_error("Порожні числові дані.");
    }

    double cost = stod(segments[2]);
    double deposit = stod(segments[3]);
    double unpaid = stod(segments[4]);

    return Construction(segments[0], segments[1], cost, deposit, unpaid);
}

ConstructionFirm::ConstructionFirm(const string& filename) : dataFilename_(filename) {
    LoadData();
}

void ConstructionFirm::SaveData() const {
    ofstream file(dataFilename_);
    if (!file.is_open()) {
        cerr << ERR_FILE_SAVE << endl;
        return;
    }

    file << CSV_HEADER << "\n";
    for (const auto& item : constructions_) {
        file << item.ToCSVString() << "\n";
    }
    file.close();
}

void ConstructionFirm::LoadData() {
    constructions_.clear();
    ifstream file(dataFilename_);

    if (!file.is_open()) {
        cerr << WARN_FILE_LOAD << endl;
        return;
    }

    string line;
    getline(file, line);
    if (line != CSV_HEADER) {
        cerr << "Попередження: Заголовок файлу не відповідає очікуваному: " << CSV_HEADER << endl;
    }

    while (getline(file, line)) {
        if (line.empty()) continue;

        try {
            constructions_.push_back(ParseConstructionFromCSV(line));
        } catch (const exception& e) {
            cerr << ERR_LOAD_LINE << line << " - " << e.what() << endl;
        }
    }
    file.close();
}

void ConstructionFirm::AddConstruction(const Construction& newConstruction) {
    constructions_.push_back(newConstruction);
}

bool ConstructionFirm::EditConstruction(int index, const Construction& updatedConstruction) {
    if (index >= 0 && index < constructions_.size()) {
        constructions_[index] = updatedConstruction;
        return true;
    }
    return false;
}

bool ConstructionFirm::DeleteConstruction(int index) {
    if (index >= 0 && index < constructions_.size()) {
        constructions_.erase(constructions_.begin() + index);
        return true;
    }
    return false;
}

void ConstructionFirm::DisplayAll() const {
    if (constructions_.empty()) {
        cout << MSG_DB_EMPTY << endl;
        return;
    }
    cout << SEPARATOR << endl;
    cout << "-------------------- Список Будов --------------------" << endl;
    for (size_t i = 0; i < constructions_.size(); ++i) {
        cout << "[" << i << "] ";
        constructions_[i].DisplayInfo();
    }
    cout << SEPARATOR << endl;
}

vector<Construction> ConstructionFirm::Search(const string& clientName) const {
    vector<Construction> results;
    for (const auto& item : constructions_) {
        if (item.GetClientName() == clientName) {
            results.push_back(item);
        }
    }
    return results;
}

void ConstructionFirm::FilterByUnpaidAmount(double maxUnpaid) const {
    cout << SEPARATOR << endl;
    cout << "-------------------- Фільтрація: Неоплачена сума <= " << fixed << setprecision(2) << maxUnpaid << " --------------------" << endl;
    vector<Construction> filtered;
    for (const auto& item : constructions_) {
        if (item.GetUnpaidAmount() <= maxUnpaid) {
            item.DisplayInfo();
            filtered.push_back(item);
        }
    }
    if (filtered.empty()) {
        cout << "Не знайдено записів, що відповідають умові фільтрації." << endl;
    }
    cout << SEPARATOR << endl;
}

void ConstructionFirm::SortByUnpaidAmount() {
    sort(constructions_.begin(), constructions_.end(), Construction::CompareByUnpaid);
    cout << MSG_SORT_SUCCESS << endl;
    DisplayAll();
}


void ConstructionFirm::FindClientWithMinUnpaid() const {
    if (constructions_.empty()) {
        cout << ERR_DB_EMPTY_SEARCH << endl;
        return;
    }

    auto minIt = min_element(constructions_.begin(), constructions_.end(), Construction::CompareByUnpaid);

    if (minIt != constructions_.end()) {
        cout << MSG_MIN_UNPAID_CLIENT << endl;
        minIt->DisplayInfo();
    }
}

void ConstructionFirm::FindMostFrequentType(int minOrders) const {
    if (constructions_.empty()) {
        cout << ERR_DB_EMPTY_FREQUENT << endl;
        return;
    }

    std::map<string, int> typeCounts;
    for (const auto& item : constructions_) {
        string fullType = item.GetType();

        size_t start = fullType.find_first_not_of(" \t");
        size_t end = fullType.find('(');
        string baseType = (start == string::npos || end == string::npos)
                          ? fullType
                          : fullType.substr(start, end - start);

        baseType.erase(baseType.find_last_not_of(" \t") + 1);

        typeCounts[baseType]++;
    }

    cout << "Типи споруд, замовлені більше ніж " << minOrders << " раз(ів): " << endl;
    bool found = false;
    for (const auto& pair : typeCounts) {
        if (pair.second > minOrders) {
            cout << "  - Тип: " << pair.first << " (Замовлено " << pair.second << " раз(ів))" << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "  - Жоден тип споруди не був замовлений більше ніж " << minOrders << " раз(ів)." << endl;
    }
}

}