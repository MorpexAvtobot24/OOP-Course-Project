#include "User.h"
#include <sstream>

namespace ConstructionFirmSystem {

    string User::ToFileString() const {
        return username_ + USER_DELIMITER + password_;
    }

    User User::FromFileString(const string& line) {
        size_t colonPos = line.find(USER_DELIMITER);
        if (colonPos == string::npos) {
            throw runtime_error("Некоректний формат файлу користувачів.");
        }
        string username = line.substr(0, colonPos);
        string password = line.substr(colonPos + 1);

        bool isAdmin = (username == ADMIN_USERNAME);

        return User(username, password, isAdmin);
    }

    void User::DisplayInfo() const {
        cout << "  - Логін: " << username_ << (isAdmin_ ? MSG_USER_ADMIN : MSG_USER_USER) << endl;
    }

}