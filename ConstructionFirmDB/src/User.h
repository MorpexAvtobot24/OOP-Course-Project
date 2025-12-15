#pragma once
#include "common.h"

namespace ConstructionFirmSystem {

    class User {
    private:
        string username_;
        string password_;
        bool isAdmin_;

    public:
        User() : username_(""), password_(""), isAdmin_(false) {}
        User(const string& username, const string& password, bool isAdmin)
            : username_(username), password_(password), isAdmin_(isAdmin) {}

        string GetUsername() const { return username_; }
        string GetPassword() const { return password_; }
        bool IsAdmin() const { return isAdmin_; }

        void SetPassword(const string& password) { password_ = password; }
        void SetAdmin(bool isAdmin) { isAdmin_ = isAdmin; }

        string ToFileString() const;
        static User FromFileString(const string& line);
        void DisplayInfo() const;
    };

}