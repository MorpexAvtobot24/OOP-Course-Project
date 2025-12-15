#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <iomanip>
#include <limits>

using std::string;
using std::cout;
using std::cerr;
using std::endl;
using std::vector;
using std::stringstream;
using std::ifstream;
using std::ofstream;
using std::exception;
using std::fixed;
using std::setprecision;
using std::runtime_error;
using std::invalid_argument;
using std::getline;
using std::numeric_limits;
using std::streamsize;

namespace ConstructionFirmSystem {

    enum class StateForm {
        Republic,
        Monarchy,
        Other
    };

    const std::string DATA_FILE_PATH = "data/constructions.csv";
    const std::string USERS_FILE_PATH = "data/users.txt";
    const char CSV_DELIMITER = ',';
    const char USER_DELIMITER = ':';
    const std::string ADMIN_USERNAME = "admin";
    const std::string DEFAULT_ADMIN_PASS = "admin123";
    const std::string CSV_HEADER = "Type,Client,Cost,Deposit,Unpaid";
    const int EXPECTED_CSV_FIELDS = 5;
    const int MIN_FREQUENT_ORDERS = 2;
    const int MAX_AUTH_ATTEMPTS = 3;

    const double MIN_COST_VALUE = 0.0;
    const double MIN_AMOUNT_VALUE = 0.0;
    const double MIN_ZERO_CHECK = 0.001;

    const std::string TYPE_RESIDENTIAL_BASE = "Житлова";
    const std::string TYPE_COMMERCIAL_BASE = "Комерційна";
    const int CHOICE_RESIDENTIAL = 1;
    const int CHOICE_COMMERCIAL = 2;

    const std::string SEPARATOR = "-------------------------------------------------------------------";
    const std::string COUNTRY_LABEL = "Країна: ";
    const std::string CAPITAL_LABEL = "Столиця: ";
    const std::string LANGUAGE_LABEL = "Державна мова: ";
    const std::string POPULATION_LABEL = "Населення: ";
    const std::string AREA_LABEL = "Площа: ";
    const std::string CURRENCY_LABEL = "Грошова одиниця: ";
    const std::string DENSITY_LABEL = "Густина населення: ";
    const std::string DESTRUCTOR_MSG_COUNTRY = " Знищення об'єкта Country: ";

    const std::string MSG_EMPTY_FIELD = "Поле не може бути порожнім. Спробуйте ще раз.";
    const std::string ERR_CSV_FORMAT = "Некоректний формат CSV. Очікується " + std::to_string(EXPECTED_CSV_FIELDS) + " полів.";
    const std::string ERR_FILE_SAVE = "Помилка: Не вдалося відкрити файл для збереження даних. Зміни не збережено!";
    const std::string WARN_FILE_LOAD = "Попередження: Файл даних не знайдено або не відкрито. Запуск з порожньою базою.";
    const std::string ERR_LOAD_LINE = "Помилка завантаження рядка: ";
    const std::string MSG_DB_EMPTY = "База даних порожня.";
    const std::string MSG_ADD_SUCCESS = "Будову успішно додано.";
    const std::string MSG_EDIT_SUCCESS = "Будову успішно відредаговано.";
    const std::string ERR_INVALID_INDEX = "Некоректний індекс.";
    const std::string MSG_DELETE_SUCCESS = "Будову успішно видалено.";
    const std::string MSG_SORT_SUCCESS = "База даних відсортована за неоплаченою сумою (найменша першою).";
    const std::string MSG_MIN_UNPAID_CLIENT = "Клієнт з мінімальною неоплаченою сумою: ";
    const std::string ERR_DB_EMPTY_SEARCH = "Неможливо знайти мінімальну суму: База даних порожня.";
    const std::string ERR_DB_EMPTY_FREQUENT = "Неможливо визначити найбільш частий тип: База даних порожня.";
    const std::string ERR_UNEXPECTED = "Виникла неочікувана помилка: ";
    const std::string ERR_AUTH_FAIL = "Невірний логін або пароль. Спробуйте ще раз.";
    const std::string MSG_AUTH_SUCCESS = "Авторизація успішна. Ласкаво просимо, ";
    const std::string ERR_LOGIN_EXISTS = "Користувач з таким логіном вже існує.";
    const std::string MSG_USER_ADD_SUCCESS = "Користувача ";
    const std::string MSG_USER_ADD_SUCCESS_END = " успішно додано.";
    const std::string ERR_ADMIN_DELETE = "Неможливо видалити обліковий запис адміністратора.";
    const std::string MSG_USER_NOT_FOUND = "Користувача не знайдено.";
    const std::string MSG_USER_DELETE_SUCCESS = "Користувача ";
    const std::string MSG_USER_DELETE_SUCCESS_END = " успішно видалено.";
    const std::string MSG_USER_ADMIN = " (АДМІНІСТРАТОР)";
    const std::string MSG_USER_USER = " (КОРИСТУВАЧ)";
    const std::string ERR_DEPOSIT_OVER_COST = "Внесок не може перевищувати вартість. Встановлено максимальну вартість.";
    const std::string MSG_SUBTYPE_CREATED = "Створено об'єкт типу: ";

    const int MENU_CHOICE_MIN = 0;
    const int MENU_CHOICE_MAX = 11;
    const int MENU_CHOICE_ADMIN = 10;

}

#endif