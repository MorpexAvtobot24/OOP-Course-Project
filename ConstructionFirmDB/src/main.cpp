#include "common.h"
#include "User.h"
#include "ConstructionFirm.h"
#include "Building.h"
#include <limits>
#include <memory>
#include <cctype>
#include <locale>
#include <functional>
#include <type_traits>
#include <clocale>
#include <windows.h>
#include <map>


namespace ConstructionFirmSystem {

void ClearInputBuffer();
string GetNonEmptyInput(const string& prompt);
void DisplayMenu(bool IsAdmin);
void DisplayHelp();
void HandleAdminMenu(class UserManager& userManager);
void RunApplication(ConstructionFirm& firm);
void HandleMainChoice(ConstructionFirm& firm, class UserManager& userManager, int choice, bool IsAdmin);

template<typename T>
T GetValidInput(const string& prompt);


class UserManager {
private:
    vector<User> users_;
    const string filename_ = USERS_FILE_PATH;

    void LoadUsers() {
        users_.clear();
        ifstream file(filename_);
        string line;

        if (!file.is_open()) {
            cerr << WARN_FILE_LOAD << endl;
            users_.push_back(User(ADMIN_USERNAME, DEFAULT_ADMIN_PASS, true));
            SaveUsers();
            return;
        }

        while (getline(file, line)) {
            if (line.empty()) continue;
            try {
                users_.push_back(User::FromFileString(line));
            } catch (const exception& e) {
                cerr << ERR_LOAD_LINE << line << " - " << e.what() << endl;
            }
        }
        file.close();
    }

    void SaveUsers() const {
        ofstream file(filename_);
        if (!file.is_open()) {
            cerr << ERR_FILE_SAVE << endl;
            return;
        }
        for (const auto& user : users_) {
            file << user.ToFileString() << "\n";
        }
        file.close();
    }

public:
    UserManager() { LoadUsers(); }
    ~UserManager() { SaveUsers(); }

    bool Authenticate(const string& username, const string& password, bool& isAdmin) const {
        for (const auto& user : users_) {
            if (user.GetUsername() == username && user.GetPassword() == password) {
                isAdmin = user.IsAdmin();
                return true;
            }
        }
        return false;
    }

    void AddUser(const string& username, const string& password) {
        for (const auto& user : users_) {
            if (user.GetUsername() == username) {
                cout << ERR_LOGIN_EXISTS << endl;
                return;
            }
        }
        users_.push_back(User(username, password, false));
        SaveUsers();
        cout << MSG_USER_ADD_SUCCESS << username << MSG_USER_ADD_SUCCESS_END << endl;
    }

    void DeleteUser(const string& username) {
        if (username == ADMIN_USERNAME) {
            cout << ERR_ADMIN_DELETE << endl;
            return;
        }

        auto it = remove_if(users_.begin(), users_.end(),
            [&](const User& u){ return u.GetUsername() == username; });

        if (it != users_.end()) {
            users_.erase(it, users_.end());
            SaveUsers();
            cout << MSG_USER_DELETE_SUCCESS << username << MSG_USER_DELETE_SUCCESS_END << endl;
        } else {
            cout << MSG_USER_NOT_FOUND << endl;
        }
    }

    void DisplayUsers() const {
        cout << SEPARATOR << endl;
        cout << "-------------------- Зареєстровані Користувачі --------------------" << endl;
        for (const auto& user : users_) {
            user.DisplayInfo();
        }
        cout << SEPARATOR << endl;
    }
};


void ClearInputBuffer() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.sync();
    }
}

string GetNonEmptyInput(const string& prompt) {
    string input_line;

    while (true) {
        cout << prompt;
        std::getline(std::cin, input_line);

        input_line.erase(std::find_if(input_line.rbegin(), input_line.rend(), [](int ch){
            return !::isspace(ch);
        }).base(), input_line.end());

        input_line.erase(input_line.begin(), std::find_if(input_line.begin(), input_line.end(), [](int ch){
            return !::isspace(ch);
        }));

        if (!input_line.empty()) {
            return input_line;
        }
        cout << MSG_EMPTY_FIELD << endl;
    }
}


template<typename T>
T GetValidInput(const string& prompt) {
    T value;
    while (true) {
        cout << prompt;
        string input_line;

        if (!std::getline(std::cin, input_line) || input_line.empty()) {
            cout << "Некоректне введення. Будь ласка, введіть коректне число." << endl;
            continue;
        }

        stringstream ss(input_line);
        if (ss >> value) {
            string remaining;
            ss >> std::ws >> remaining;

            if (!remaining.empty()) {
                 cout << "Некоректне введення. Залишилися зайві символи." << endl;
                 continue;
            }

            if (value < MIN_AMOUNT_VALUE) {
                cout << "Некоректне введення. Значення має бути невід'ємним." << endl;
                continue;
            }
            break;
        }
        cout << "Некоректне введення. Будь ласка, введіть коректне число." << endl;
    }
    return value;
}


void DisplayHelp() {
    cout << "\n" << SEPARATOR << endl;
    cout << "              ДОПОМОГА ТА ІНСТРУКЦІЇ        " << endl;
    cout << SEPARATOR << endl;
    cout << "Ця програма керує базою даних будівельної фірми." << endl;
    cout << "Правила використання:" << endl;
    cout << " - Дані завантажуються/зберігаються у '" << DATA_FILE_PATH << "'." << endl;
    cout << " - Логіни/паролі зберігаються у '" << USERS_FILE_PATH << "'." << endl;
    cout << " - Вводьте цифри для вибору меню (0-11)." << endl;
    cout << "Правила введення даних:" << endl;
    cout << " - Тип будови та прізвище клієнта є текстовими рядками." << endl;
    cout << " - Вартість, внесок та неоплачена сума мають бути невід'ємними числами." << endl;
    cout << " - Система автоматично розраховує Неоплачену Суму = Вартість - Внесок." << endl;
    cout << SEPARATOR << endl;
}

void DisplayMenu(bool IsAdmin) {
    cout << "\n" << SEPARATOR << endl;
    cout << "  СИСТЕМА УПРАВЛІННЯ БАЗОЮ: БУДІВЕЛЬНА ФІРМА" << endl;
    cout << SEPARATOR << endl;

    cout << "1. Переглянути всі будови" << endl;
    cout << "2. Додати нову будову" << endl;
    cout << "3. Редагувати існуючу будову" << endl;
    cout << "4. Видалити будову" << endl;
    cout << "5. Пошук за прізвищем клієнта" << endl;
    cout << "6. Сортування за неоплаченою сумою (Мін)" << endl;
    cout << "7. Фільтрація за неоплаченою сумою (Макс)" << endl;
    cout << "8. Знайти клієнта з мінімальною неоплаченою сумою" << endl;
    cout << "9. Знайти найбільш частий тип споруди" << endl;

    if (IsAdmin) {
        cout << "10. Керування користувачами (Тільки Адмін)" << endl;
    }

    cout << "11. Допомога/Інструкція Користувача" << endl;
    cout << "0. Вихід та збереження" << endl;
    cout << "Введіть ваш вибір: ";
}

void HandleAdminMenu(UserManager& userManager) {
    int choice = -1;
    do {
        cout << "\n-------------------- Керування користувачами (Адміністратор) --------------------" << endl;
        cout << "1. Переглянути всіх Користувачів" << endl;
        cout << "2. Додати нового користувача" << endl;
        cout << "3. Видалити користувача" << endl;
        cout << "0. Назад до головного меню" << endl;

        choice = GetValidInput<int>("Введіть ваш вибір: ");

        switch (choice) {
            case 1:
                userManager.DisplayUsers();
                break;
            case 2: {
                string uname = GetNonEmptyInput("Введіть новий логін: ");
                string pword = GetNonEmptyInput("Введіть новий пароль: ");
                userManager.AddUser(uname, pword);
                break;
            }
            case 3: {
                string uname = GetNonEmptyInput("Введіть логін користувача для видалення: ");
                userManager.DeleteUser(uname);
                break;
            }
            case 0:
                return;
            default:
                cout << "Некоректний вибір." << endl;
        }
    } while (choice != 0);
}


void HandleMainChoice(ConstructionFirm& firm, UserManager& userManager, int choice, bool IsAdmin) {

    try {
        if (IsAdmin && choice == 10) {
            HandleAdminMenu(userManager);
            return;
        }
        if (choice == 11) {
            DisplayHelp();
            return;
        }

        switch (choice) {
            case 1:
                firm.DisplayAll();
                break;
            case 2: {

                int subtype_choice = GetValidInput<int>("Оберіть тип будови (1 - Житлова, 2 - Комерційна): ");

                std::unique_ptr<Building> building_ptr;
                string base_type;

                if (subtype_choice == CHOICE_RESIDENTIAL) {
                    base_type = TYPE_RESIDENTIAL_BASE;
                    building_ptr = std::make_unique<ResidentialBuilding>(base_type);
                } else if (subtype_choice == CHOICE_COMMERCIAL) {
                    base_type = TYPE_COMMERCIAL_BASE;
                    building_ptr = std::make_unique<CommercialBuilding>(base_type);
                } else {
                    cout << "Некоректний вибір типу будови. Операція скасована." << endl;
                    return;
                }

                cout << MSG_SUBTYPE_CREATED << building_ptr->GetDescription() << endl;

                string type = GetNonEmptyInput("Введіть назву споруди (напр., Склад, Офіс): ");
                string clientName = GetNonEmptyInput("Введіть прізвище клієнта: ");

                double cost = GetValidInput<double>("Введіть вартість будови: ");
                double deposit = GetValidInput<double>("Введіть суму внеску: ");

                if (deposit > cost) {
                    cout << ERR_DEPOSIT_OVER_COST << endl;
                    deposit = cost;
                }
                double unpaid = cost - deposit;
                firm.AddConstruction(Construction(type + " (" + base_type + ")", clientName, cost, deposit, unpaid));
                cout << MSG_ADD_SUCCESS << endl;
                break;
            }
            case 3: {
                firm.DisplayAll();
                int index = GetValidInput<int>("Введіть індекс будови для редагування: ");
                if (index >= 0 && index < firm.GetConstructions().size()) {
                    const Construction& current = firm.GetConstructions()[index];

                    string type = GetNonEmptyInput("Введіть НОВИЙ тип будови (поточний: " + current.GetType() + "): ");
                    string clientName = GetNonEmptyInput("Введіть НОВЕ прізвище клієнта (поточне: " + current.GetClientName() + "): ");

                    stringstream promptCost;
                    promptCost << "Введіть НОВУ вартість будови (поточна: " << fixed << setprecision(2) << current.GetCost() << "): ";
                    double cost = GetValidInput<double>(promptCost.str());

                    stringstream promptDeposit;
                    promptDeposit << "Введіть НОВУ суму внеску (поточна: " << fixed << setprecision(2) << current.GetDeposit() << "): ";
                    double deposit = GetValidInput<double>(promptDeposit.str());

                    if (deposit > cost) {
                        cout << ERR_DEPOSIT_OVER_COST << endl;
                        deposit = cost;
                    }
                    double unpaid = cost - deposit;

                    firm.EditConstruction(index, Construction(type, clientName, cost, deposit, unpaid));
                    cout << MSG_EDIT_SUCCESS << endl;
                } else {
                    cout << ERR_INVALID_INDEX << endl;
                }
                break;
            }
            case 4: {
                firm.DisplayAll();
                int index = GetValidInput<int>("Введіть індекс будови для видалення: ");

                if (index >= 0 && index < firm.GetConstructions().size()) {
                    const Construction& item_to_delete = firm.GetConstructions()[index];

                    cout << "Ви впевнені, що хочете видалити об'єкт [" << index << "] \"" << item_to_delete.GetType() << "\"? (y/n): ";

                    string confirmation;
                    std::getline(std::cin, confirmation);

                    if (confirmation == "y" || confirmation == "Y") {
                        if (firm.DeleteConstruction(index)) {
                            cout << MSG_DELETE_SUCCESS << endl;
                        }
                    } else {
                        cout << "Видалення скасовано." << endl;
                    }
                } else {
                    cout << ERR_INVALID_INDEX << endl;
                }
                break;
            }
            case 5: {
                string clientName = GetNonEmptyInput("Введіть прізвище клієнта для пошуку: ");

                vector<Construction> results = firm.Search(clientName);
                if (!results.empty()) {
                    cout << SEPARATOR << endl;
                    cout << "-------------------- Результати Пошуку для " << clientName << " --------------------" << endl;
                    for (const auto& item : results) {
                        item.DisplayInfo();
                    }
                    cout << SEPARATOR << endl;
                } else {
                    cout << "Не знайдено будов для клієнта " << clientName << "." << endl;
                }
                break;
            }
            case 6:
                firm.SortByUnpaidAmount();
                break;
            case 7: {
                double maxUnpaid = GetValidInput<double>("Введіть максимальну неоплачену суму для фільтрації: ");
                firm.FilterByUnpaidAmount(maxUnpaid);
                break;
            }
            case 8:
                firm.FindClientWithMinUnpaid();
                break;
            case 9:
                firm.FindMostFrequentType(MIN_FREQUENT_ORDERS);
                break;
            case 0:
                break;
            default:
                cout << "Некоректний вибір. Спробуйте ще раз." << endl;
        }
    } catch (const std::exception& e) {
        cerr << ERR_UNEXPECTED << e.what() << endl;
    }
}

void RunApplication(ConstructionFirm& firm) {
    UserManager userManager;
    string loggedInUser;
    bool isAdmin = false;
    bool authenticated = false;
    int attempts = 0;

    while (!authenticated && attempts < MAX_AUTH_ATTEMPTS) {

        cout << "\n-------------------- АВТОРИЗАЦІЯ КОРИСТУВАЧА --------------------" << endl;
        string username, password;
        cout << "Введіть логін: ";
        std::getline(std::cin, username);
        cout << "Введіть пароль: ";
        std::getline(std::cin, password);

        if (userManager.Authenticate(username, password, isAdmin)) {
            loggedInUser = username;
            authenticated = true;
            cout << MSG_AUTH_SUCCESS << loggedInUser << "!" << endl;
        } else {
            attempts++;
            cout << ERR_AUTH_FAIL << endl;
        }
    }

    if (!authenticated) {
        cerr << "Кількість спроб авторизації вичерпана. Програма завершує роботу." << endl;
        return;
    }

    int choice = -1;
    do {
        DisplayMenu(isAdmin);

        choice = GetValidInput<int>("");

        if (choice == 0) {
             break;
        }

        HandleMainChoice(firm, userManager, choice, isAdmin);

    } while (true);
}

}


using namespace ConstructionFirmSystem;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    std::setlocale(LC_ALL, "uk_UA.UTF-8");

    try {
        ConstructionFirm firm(DATA_FILE_PATH);
        RunApplication(firm);
    } catch (const std::exception& e) {
        cerr << "Критична помилка програми: " << e.what() << endl;
        return 1;
    }

    return 0;
}