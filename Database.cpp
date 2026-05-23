#include "Database.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <cmath>
#include <set>
#include <limits>

// ── Вспомогательные функции ─────────────────────────────────────────────────

static CDate parseDate(const std::string& s) {
    // Ожидаемый формат в файле: YYYY.MM.DD
    CDate d;
    sscanf_s(s.c_str(), "%hu.%hu.%hu", &d.year, &d.month, &d.day);
    return d;
}

static CDate inputDate(const std::string& prompt) {
    CDate d;
    std::string line;
    while (true) {
        std::cout << prompt << " (ДД.ММ.ГГГГ): ";
        std::getline(std::cin, line);
        if (sscanf_s(line.c_str(), "%hu.%hu.%hu", &d.day, &d.month, &d.year) == 3
            && d.day >= 1 && d.day <= 31
            && d.month >= 1 && d.month <= 12
            && d.year >= 1900 && d.year <= 2100)
            return d;
        std::cout << "  Неверный формат. Попробуйте снова.\n";
    }
}

static float inputFloat(const std::string& prompt, float minVal = 0.0f) {
    float v;
    std::string line;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, line);
        try {
            v = std::stof(line);
            if (v >= minVal) return v;
        } catch (...) {}
        std::cout << "  Неверное значение. Попробуйте снова.\n";
    }
}

static std::string inputNonEmpty(const std::string& prompt) {
    std::string s;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, s);
        if (!s.empty()) return s;
        std::cout << "  Поле не может быть пустым.\n";
    }
}

// ── Шапка таблицы ───────────────────────────────────────────────────────────

void Database::printHeader() const {
    const std::string sep(102, '-');
    std::cout << sep << "\n";
    std::cout
        << std::setw(4)  << std::right << "№"              << " | "
        << std::setw(22) << std::left  << "Расчётный номер" << " | "
        << std::setw(28) << std::left  << "ФИО клиента"    << " | "
        << std::setw(13) << std::right << "Сумма (руб.)"   << " | "
        << std::setw(7)  << std::right << "Ставка"         << " | "
        << std::setw(10) << std::left  << "Дата откр."     << " | "
        << "Карта\n";
    std::cout << sep << "\n";
}

// ── Загрузка из файла ────────────────────────────────────────────────────────

bool Database::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "  Ошибка: не удалось открыть файл \"" << filename << "\"\n";
        return false;
    }
    accounts.clear();
    std::string line;
    int lineNum = 0;
    while (std::getline(file, line)) {
        ++lineNum;
        if (line.empty()) continue;
        std::istringstream ss(line);
        std::string num, name, balStr, rateStr, dateStr, cardStr;
        if (!std::getline(ss, num,     '|') || !std::getline(ss, name,    '|') ||
            !std::getline(ss, balStr,  '|') || !std::getline(ss, rateStr, '|') ||
            !std::getline(ss, dateStr, '|') || !std::getline(ss, cardStr, '|')) {
            std::cout << "  Предупреждение: строка " << lineNum << " пропущена (неверный формат).\n";
            continue;
        }
        try {
            BankAccount acc(num, name,
                std::stof(balStr), std::stof(rateStr),
                parseDate(dateStr), cardStr == "1");
            accounts.push_back(acc);
        } catch (...) {
            std::cout << "  Предупреждение: строка " << lineNum << " пропущена (ошибка данных).\n";
        }
    }
    std::cout << "  Загружено " << accounts.size() << " записей из \"" << filename << "\".\n";
    return true;
}

// ── Сохранение в файл ────────────────────────────────────────────────────────

bool Database::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "  Ошибка: не удалось создать файл \"" << filename << "\"\n";
        return false;
    }
    for (const auto& acc : accounts) {
        file << acc.accountNumber << "|"
             << acc.clientName    << "|"
             << std::fixed << std::setprecision(2) << acc.balance << "|"
             << acc.interestRate  << "|"
             << std::setfill('0')
             << std::setw(4) << acc.openDate.year  << "."
             << std::setw(2) << acc.openDate.month << "."
             << std::setw(2) << acc.openDate.day   << "|"
             << std::setfill(' ')
             << (acc.hasCard ? "1" : "0") << "\n";
    }
    std::cout << "  Сохранено " << accounts.size() << " записей в \"" << filename << "\".\n";
    return true;
}

// ── Просмотр БД ──────────────────────────────────────────────────────────────

void Database::display() const {
    if (accounts.empty()) {
        std::cout << "  БД пуста.\n";
        return;
    }
    printHeader();
    for (int i = 0; i < (int)accounts.size(); ++i)
        accounts[i].printRow(i + 1);
    std::cout << std::string(102, '-') << "\n";
    std::cout << "  Всего записей: " << accounts.size() << "\n";
}

// ── Добавление записи ────────────────────────────────────────────────────────

void Database::addRecord() {
    std::cout << "\n  --- Добавление новой записи ---\n";
    BankAccount acc;
    acc.accountNumber = inputNonEmpty("  Расчётный номер: ");
    acc.clientName    = inputNonEmpty("  ФИО клиента: ");
    acc.balance       = inputFloat("  Сумма на счёту (руб.): ", 0.0f);
    acc.interestRate  = inputFloat("  Процентная ставка (% годовых): ", 0.0f);
    acc.openDate      = inputDate("  Дата открытия счёта");
    std::string ans;
    while (true) {
        std::cout << "  Привязана ли карта? (д/н): ";
        std::getline(std::cin, ans);
        if (ans == "д" || ans == "Д" || ans == "y" || ans == "Y") { acc.hasCard = true;  break; }
        if (ans == "н" || ans == "Н" || ans == "n" || ans == "N") { acc.hasCard = false; break; }
        std::cout << "  Введите 'д' или 'н'.\n";
    }
    accounts.push_back(acc);
    std::cout << "  Запись добавлена.\n";
}

// ── Удаление записи ──────────────────────────────────────────────────────────

bool Database::deleteRecord(int index) {
    if (index < 1 || index > (int)accounts.size()) {
        std::cout << "  Ошибка: номер записи " << index << " вне диапазона 1–" << accounts.size() << ".\n";
        return false;
    }
    std::cout << "  Удалена запись " << index << ": " << accounts[index - 1].clientName
              << " (" << accounts[index - 1].accountNumber << ")\n";
    accounts.erase(accounts.begin() + index - 1);
    return true;
}

// ── Сортировка по расчётному номеру ──────────────────────────────────────────

void Database::sortByAccountNumber() {
    std::sort(accounts.begin(), accounts.end(), [](const BankAccount& a, const BankAccount& b) {
        return a.accountNumber < b.accountNumber;
    });
    std::cout << "  БД отсортирована по расчётному номеру.\n";
}

// ── Поиск по расчётному номеру ────────────────────────────────────────────────

void Database::searchByAccountNumber(const std::string& number) const {
    bool found = false;
    for (int i = 0; i < (int)accounts.size(); ++i) {
        if (accounts[i].accountNumber == number) {
            if (!found) { printHeader(); found = true; }
            accounts[i].printRow(i + 1);
        }
    }
    if (!found)
        std::cout << "  Счёт с номером \"" << number << "\" не найден.\n";
    else
        std::cout << std::string(102, '-') << "\n";
}

// ── Выборка по диапазону дат открытия ────────────────────────────────────────

void Database::selectByDateRange(const CDate& from, const CDate& to) const {
    bool found = false;
    for (int i = 0; i < (int)accounts.size(); ++i) {
        if (accounts[i].openDate >= from && accounts[i].openDate <= to) {
            if (!found) {
                std::cout << "  Счета, открытые с " << from.toString()
                          << " по " << to.toString() << ":\n";
                printHeader();
                found = true;
            }
            accounts[i].printRow(i + 1);
        }
    }
    if (!found)
        std::cout << "  Счета в указанном диапазоне дат не найдены.\n";
    else
        std::cout << std::string(102, '-') << "\n";
}

// ── Задача 1: клиенты для пролонгации ────────────────────────────────────────

void Database::findClientsForProlongation(const CDate& today) const {
    // Счёт требует пролонгации, если открыт более года назад
    CDate threshold(today.year - 1, today.month, today.day);

    std::set<std::string> unique;
    for (const auto& acc : accounts)
        if (acc.openDate <= threshold)
            unique.insert(acc.clientName);

    std::cout << "\n  Текущая дата: " << today.toString() << "\n";
    std::cout << "  Порог (более 1 года назад): " << threshold.toString() << "\n\n";

    if (unique.empty()) {
        std::cout << "  Клиентов для пролонгации нет.\n";
        return;
    }
    std::cout << "  Клиенты для оповещения о пролонгации (" << unique.size() << " чел.):\n";
    int i = 1;
    for (const auto& name : unique)
        std::cout << "    " << std::setw(3) << i++ << ". " << name << "\n";
}

// ── Задача 2: прогноз через m месяцев ────────────────────────────────────────

void Database::createForecastDB(int months, const std::string& filename) const {
    // Сложные проценты: S = P * (1 + r/100/12)^m
    Database forecast = *this;
    for (auto& acc : forecast.accounts) {
        double factor = std::pow(1.0 + acc.interestRate / 100.0 / 12.0, months);
        acc.balance = static_cast<float>(acc.balance * factor);
    }
    std::cout << "\n  Прогноз на " << months << " мес. (сложные %): S = P * (1 + r/100/12)^m\n";
    forecast.saveToFile(filename);
    std::cout << "  Первые 5 строк прогноза:\n";
    forecast.printHeader();
    int limit = std::min(5, forecast.size());
    for (int i = 0; i < limit; ++i)
        forecast.accounts[i].printRow(i + 1);
    std::cout << std::string(102, '-') << "\n";
}
